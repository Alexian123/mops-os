#include <stdio.h>
#include <string.h>

#define LINE_BUFF_BYTES 1024

int main(int argc, char **argv) {
    printf("Started mojosh.\n");

    char line_buf[LINE_BUFF_BYTES] = "";
    memset(line_buf, 0, sizeof(line_buf));

    for (;;) {
        printf("(ojo)-> ");
        gets(line_buf, LINE_BUFF_BYTES);
        printf("\nCommand: %s\n", line_buf);
    }
    return 0;
}