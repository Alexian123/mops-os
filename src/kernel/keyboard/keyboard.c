#include <keyboard.h>

#include <arch/i686/tasks/task.h>
#include <arch/i686/drivers/kbd/ps2_keyboard.h>

#include <process/process.h>
#include <types.h>
#include <status.h>

static struct keyboard *kbd_list_head = NULL;
static struct keyboard *kbd_list_tail = NULL;

static int _keyboard_get_tail_index(struct keyboard_buffer *buf);

void keyboard_init(void) {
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

int keyboard_push(char c) {
    if (c == 0) return -STATUS_INVALID_ARG_ERROR;

    PROCESS *proc = process_get_current();
    if (!proc) return -STATUS_IO_ERROR;

    struct keyboard_buffer* kbd_buf = process_get_keyboard_buffer(proc);
    if (!kbd_buf) return -STATUS_NO_MEMORY_ERROR;

    int real_index = _keyboard_get_tail_index(kbd_buf);
    if (real_index < 0 || real_index >= KEYBOARD_BUFFER_SIZE) 
        return -STATUS_UNKNOWN_ERROR;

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