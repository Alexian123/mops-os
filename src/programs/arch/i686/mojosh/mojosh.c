#include <stdio.h>
#include <string.h>
#include <mopstd.h>
#include <stdlib.h>

#include "parser.h"

#define LINE_BUFF_BYTES 1024
#define PROCS_LIST_MAX 16

int main(int argc, char **argv) {
    printf("Started mojosh.\n");

    char line_buf[LINE_BUFF_BYTES] = "";
    int pid_list[PROCS_LIST_MAX];
    char proc_name[LINE_BUFF_BYTES] = "";

    int res = 0;
    for (;;) {
        memset(line_buf, 0, sizeof(line_buf));

        if (res < 0) {
            printf("[%d]", res);
        }
        printf("(ojo)-> ");

        gets(line_buf, LINE_BUFF_BYTES);
        printf("\n");

        int argc = 0;
        char **argv = parse_line(line_buf, LINE_BUFF_BYTES, &argc);

        if (!argv)  continue;

        if (strcmp(*argv, "run") == 0) {
            strcpy(line_buf, "0:/");
            strcat(line_buf, argv[1]);
            res = exec(line_buf, argc - 1, argv + 1);
            if (res > 0) {  // valid pid
                if (proc_bring_to_front(res) == 0) {
                    res = await(res);   // blocks current process
                }
            }
        } else if (strcmp(*argv, "runb") == 0) {
            strcpy(line_buf, "0:/");
            strcat(line_buf, argv[1]);
            res = exec(line_buf, argc - 1, argv + 1);
            if (res > 0) {
                printf("Started process %s with pid %d in the background\n", argv[1], res);
            }
        } else if (strcmp(*argv, "ps") == 0) {
            memset(pid_list, 0, PROCS_LIST_MAX);
            res = proc_list(pid_list, PROCS_LIST_MAX);
            if (res < 0) continue;
            printf("pid\tname\n");
            int get_name_res = 0;
            for (int i = 0; i < res; ++i) {
                memset(proc_name, 0, sizeof(proc_name));
                get_name_res = proc_get_name(pid_list[i], proc_name, sizeof(proc_name));
                if (get_name_res < 0) break;
                printf("%d\t%s\n", pid_list[i], proc_name);
            }
            res = get_name_res;
        } else if (strcmp(*argv, "kill") == 0) {
            int pid = atoi(argv[1]);
            if (pid <= 0) {
                res = -9;
            } else {
                res = proc_signal(pid, 1);
            }
        } else if (strcmp(*argv, "pid") == 0) {
            res = proc_get_pid();
            if (res >= 0) {
                printf("pid: %u\n", res);
                res = 0;
            }
        } else if (strcmp(*argv, "fg") == 0) {
            res =  proc_bring_to_front(atoi(argv[1]));
        } else {
            res = -1;
            printf("Unknown command: %s\n", line_buf);
        }
    }

    for(;;);
    return 0;
}