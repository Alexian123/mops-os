#ifndef __INT80H_H__
#define __INT80H_H__

struct interrupt_frame;

enum int80h_command_id
{
    CMD0_TEST       = 0,
    CMD1_PUTS       = 1
};

void int80h_init(void);
int int80h_handle_command(int cmd, struct interrupt_frame *fp);

#endif