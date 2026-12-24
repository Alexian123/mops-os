#ifndef __KEYBOARD_H__
#define __KEYBOARD_H__

#include <config.h>

#define KBD_MOD_NONE        0
#define KBD_MOD_SHIFT       1
#define KBD_MOD_ALT         2
#define KBD_MOD_CTRL        3
#define KBD_MOD_CAPSLOCK    4

typedef int kbd_mod_t;

typedef int (*kbd_init_func_t)(void);

// keyboard interface
struct keyboard
{
    kbd_init_func_t init;
    char name[MAX_KEYBOARD_DRV_NAME_LEN];
    struct keyboard *next;
};

struct keyboard_buffer
{
    char buffer[KEYBOARD_BUFFER_SIZE];
    int tail;
    int head;
    int shift;
    int ctrl;
    int alt;
    int caps;
};

void keyboard_init(void);
int keyboard_add(struct keyboard *kbd);

int keyboard_push(char c);
int keyboard_pop(char *out_c);
int keyboard_backspace(void);
void keyboard_update_modifiers(kbd_mod_t mod, int pressed);

#endif