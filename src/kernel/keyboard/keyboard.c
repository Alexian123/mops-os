#include <keyboard.h>

#include <arch/i686/tasks/task.h>
#include <arch/i686/drivers/kbd/ps2_keyboard.h>

#include <process/process.h>
#include <types.h>
#include <status.h>

#include <libk/ctype.h>
#include <libk/string.h>

struct keyboard_mods
{
    int shift;
    int ctrl;
    int alt;
    int caps;
};

static const char SHIFT_MAP[] = {
    ['1'] = '!', ['2'] = '@', ['3'] = '#', ['4'] = '$',
    ['5'] = '%', ['6'] = '^', ['7'] = '&', ['8'] = '*',
    ['9'] = '(', ['0'] = ')', ['-'] = '_', ['='] = '+',
    ['`'] = '~', ['['] = '{', [']'] = '}', ['\\'] = '|',
    [';'] = ':', ['\''] = '"', [','] = '<', ['.'] = '>', ['/'] = '?'
};

static struct keyboard *kbd_list_head = NULL;
static struct keyboard *kbd_list_tail = NULL;
static struct keyboard_mods mods;

static int _keyboard_get_tail_index(struct keyboard_buffer *buf);

void keyboard_init(void) {
    memset(&mods, 0, sizeof(mods));
    keyboard_add(ps2_keyboard_init());
}

int keyboard_add(struct keyboard *kbd) {
    if (!kbd || !kbd->init)
        return -STATUS_INVALID_ARG_ERROR;

    if (kbd_list_tail) {
        kbd_list_tail->next = kbd;
    } else {
        kbd_list_head = kbd;
    }

    kbd_list_tail = kbd;

    return kbd->init();
}

void keyboard_update_modifiers(kbd_mod_t mod, int pressed) {
    switch (mod) {
        case KBD_MOD_SHIFT:
            mods.shift = pressed;
            break;

        case KBD_MOD_CTRL:
            mods.ctrl = pressed;
            break;

        case KBD_MOD_ALT:
            mods.alt = pressed;
            break;

        case KBD_MOD_CAPSLOCK:
            if (pressed) {
                mods.caps = !mods.caps; // toggle on press
            }
            break;

        default:
            break;
    }
}

int keyboard_push(char c) {
    if (c == 0) return -STATUS_INVALID_ARG_ERROR;

    PROCESS *proc = process_get_current();
    if (!proc) return -STATUS_IO_ERROR;

    struct keyboard_buffer* kbd_buf = process_get_keyboard_buffer(proc);
    if (!kbd_buf) return -STATUS_NO_MEMORY_ERROR;

    int real_index = _keyboard_get_tail_index(kbd_buf);
    if (real_index < 0 || real_index >= KEYBOARD_BUFFER_SIZE) 
        return -STATUS_UNKNOWN_ERROR;

    if (isalpha(c)) {
        c = tolower(c);

        // signal kill with ctrl+c
        if (c == 'c' && mods.ctrl) {
            PROCESS *parent = process_get_parent(proc);
            pid_t pid = process_get_pid(proc);
            process_set_child_state(parent, pid, CHILD_STATE_TERMINATED);
            process_set_child_exit_code(parent, pid, -2000);
            process_terminate(proc);
            return STATUS_OK;
        }

        if (mods.shift ^ mods.caps) {
            c = toupper(c);
        }
    } else if (mods.shift && SHIFT_MAP[(int)c]) {
        c = SHIFT_MAP[(int)c];
    }

    kbd_buf->buffer[real_index] = c;
    kbd_buf->tail++;

    return STATUS_OK;
}

int keyboard_pop(char *out_c) {
    TASK *task = task_get_current();
    if (!task) return -STATUS_IO_ERROR;

    PROCESS *proc = task_get_process(task);
    if (!proc) return -STATUS_IO_ERROR;

    struct keyboard_buffer* kbd_buf = process_get_keyboard_buffer(proc);
    if (!kbd_buf) return -STATUS_NO_MEMORY_ERROR;

    int real_index = kbd_buf->head % sizeof(kbd_buf->buffer);
    if (real_index < 0 || real_index >= KEYBOARD_BUFFER_SIZE) 
        return -STATUS_UNKNOWN_ERROR;

    char c = kbd_buf->buffer[real_index];
    if (c == 0) {
        return -STATUS_BUFFER_EMPTY;
    }

    kbd_buf->buffer[real_index] = 0;
    kbd_buf->head++;

    if (out_c) {
        *out_c = c;
    }

    return STATUS_OK;
}

int keyboard_backspace(void) {
    PROCESS *proc = process_get_current();
    if (!proc) return -STATUS_IO_ERROR;

    struct keyboard_buffer* kbd_buf = process_get_keyboard_buffer(proc);
    if (!kbd_buf) return -STATUS_NO_MEMORY_ERROR;

    kbd_buf->tail--;

    int real_index = _keyboard_get_tail_index(kbd_buf);
    if (real_index < 0 || real_index >= KEYBOARD_BUFFER_SIZE) 
        return -STATUS_UNKNOWN_ERROR;

    kbd_buf->buffer[real_index] = 0;
    return STATUS_OK;
}

static int _keyboard_get_tail_index(struct keyboard_buffer *buf) {
    if (!buf) return -STATUS_INVALID_ARG_ERROR;
    return buf->tail % sizeof(buf->buffer);
}