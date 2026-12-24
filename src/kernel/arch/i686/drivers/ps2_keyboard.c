#include <arch/i686/drivers/kbd/ps2_keyboard.h>
#include <arch/i686/port_io.h>
#include <arch/i686/interrupts/idt.h>
#include <arch/i686/kernel_utils.h>
#include <arch/i686/tasks/task.h>

#include <config.h>
#include <status.h>
#include <types.h>

#include <libk/string.h>

#define PS2_CMD_PORT                    0x64
#define PS2_DATA_PORT                   0x60
#define PS2_CMD_ENABLE_FIRST_PORT       0xAE
#define PS2_KEYBOARD_IRQ                0x21

#define KEY_RELEASED        0x80

static const u8 kbd_scan_code_set_1[] = {
    0x00, 0x1B, '1', '2', '3', '4', '5',
    '6', '7', '8', '9', '0', '-', '=',
    0x08, '\t', 'Q', 'W', 'E', 'R', 'T',
    'Y', 'U', 'I', 'O', 'P', '[', ']',
    0x0d, 0x00, 'A', 'S', 'D', 'F', 'G',
    'H', 'J', 'K', 'L', ';', '\'', '`', 
    0x00, '\\', 'Z', 'X', 'C', 'V', 'B',
    'N', 'M', ',', '.', '/', 0x00, '*',
    0x00, 0x20, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, '7', '8', '9', '-', '4', '5',
    '6', '+', '1', '2', '3', '0', '.'
};

static struct keyboard ps2_kbd;

static int _ps2_keyboard_init_func(void);
static u8 _ps2_keyboard_parse_scan_code(u8 scan_code);
static void _ps2_keyboard_interrupt_handler(int interrupt);

struct keyboard* ps2_keyboard_init(void) {
    memset(&ps2_kbd, 0, sizeof(ps2_kbd));
    strncpy(ps2_kbd.name, "PS/2 Keyboard", MAX_KEYBOARD_DRV_NAME_LEN);
    ps2_kbd.init = _ps2_keyboard_init_func;
    ps2_kbd.next = NULL;
    return &ps2_kbd;
}

static int _ps2_keyboard_init_func(void) {
    outb(PS2_CMD_PORT, PS2_CMD_ENABLE_FIRST_PORT);
    idt_set_callback(PS2_KEYBOARD_IRQ, _ps2_keyboard_interrupt_handler);
    return STATUS_OK;
}

static u8 _ps2_keyboard_parse_scan_code(u8 scan_code) {
    szt scan_code_size = sizeof(kbd_scan_code_set_1) / sizeof(u8);
    if (scan_code >= scan_code_size)
        return 0;

    u8 c = kbd_scan_code_set_1[scan_code];
    // TODO: handle caps-lock & shift
    return c;
}

static void _ps2_keyboard_interrupt_handler(int interrupt) {
    kernel_resume(); // switch to kernel page

    u8 scan_code = inb(PS2_DATA_PORT);
    inb(PS2_DATA_PORT); // ignore extra byte

    if (scan_code & KEY_RELEASED) {
        return;
    }

    u8 c = _ps2_keyboard_parse_scan_code(scan_code);
    if (c != 0) {
        keyboard_push(c);
    }

    task_resume_current();  // switch back to task page
}