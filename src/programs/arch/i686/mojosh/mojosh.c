#include <stdio.h>
#include <string.h>
#include <mopstd.h>

#include "parser.h"

#define LINE_BUFF_BYTES 1024

int main(int argc, char **argv) {
    printf("Started mojosh.\n");

    char line_buf[LINE_BUFF_BYTES] = "";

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
            res = exec(line_buf, argc - 1, argv + 1, 0);
        } else if (strcmp(*argv, "runb") == 0) {
            strcpy(line_buf, "0:/");
            strcat(line_buf, argv[1]);
            res = exec(line_buf, argc - 1, argv + 1, 1);
        } else {
            res = -1;
            printf("Unknown command: %s\n", line_buf);
        }
    }
    return 0;
}