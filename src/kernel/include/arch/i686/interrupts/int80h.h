#ifndef __INT80H_H__
#define __INT80H_H__

struct interrupt_frame;

typedef int (*int80h_command_func_t)(struct interrupt_frame *fp);

typedef enum int80h_command_id
{
    CMD0_PROC_EXIT                  = 0,
    CMD1_PROC_EXEC                  = 1,
    CMD2_PROC_GET_ARGS              = 2,
    CMD3_GETC                       = 3,
    CMD4_PUTC                       = 4,
    CMD5_MALLOC                     = 5,
    CMD6_FREE                       = 6,
    CMD7_PROC_QUERY_CHILD           = 7,
    CMD8_UNUSED                                   = 8,
    CMD9_PROC_LIST                  = 9,
    CMD10_PROC_GET_NAME             = 10,
    CMD11_PROC_SIGNAL               = 11,
    CMD12_PROC_GET_SELF_PID         = 12,
    CMD13_PROC_BRING_TO_FRONT       = 13
} int80h_cmd_id_t;

void int80h_init(void);
int int80h_handle_command(int cmd, struct interrupt_frame *fp);
void int80h_register_command(int80h_cmd_id_t cmd_id, int80h_command_func_t command);

#endif