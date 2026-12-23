#include <stdio.h>
#include <string.h>
#include <mopstd.h>

#include "parser.h"

#define LINE_BUFF_BYTES 1024

int main(int argc, char **argv) {
    printf("Started mojosh.\n");

    char line_buf[LINE_BUFF_BYTES] = "";
    memset(line_buf, 0, sizeof(line_buf));

    int res = 0;
    for (;;) {
        if (res < 0) {
            printf("[%d]", res);
        }
        printf("(ojo)-> ");
        gets(line_buf, LINE_BUFF_BYTES);
        printf("\n");

        int argc = 0;
        char **argv = parse_line(line_buf, LINE_BUFF_BYTES, &argc);
        if (argv) {
            for (int i = 0; i < argc; ++i) {
                printf("arg[%d]=%s\n", i, argv[i]);
            }
        }

        // char path[LINE_BUFF_BYTES + 3] = "0:/";
        // strcat(path, line_buf);
        // res = exec(path);
    }
    return 0;
}