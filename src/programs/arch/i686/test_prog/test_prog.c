#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define TEST_STR "Hello, World from user land!\n"

int main(int argc, char **argv) {
    printf("Started testprog\n");

    while(1);

    // do someting slow
    for (int i = 0; i < 30000; ++i) {
        void *ptr = malloc(1024);
        memset(ptr, 0xFF, 1024);
        free(ptr);
    }

    printf("Terminating testprog\n");
    return -2000;

    printf("Received %d cli args\n", argc);
    for (int i = 0; i < argc; ++i) {
        printf("arg%d = %s\n", i, argv[i]);
    }

    char *str = malloc(sizeof(TEST_STR));
    if (!str) {
        printf("No memory for malloc!\n");
    } else {
        strcpy(str, TEST_STR);
        printf("Allocated %d bytes at address 0x%x: %s", (int)sizeof(TEST_STR), (uint32_t)str, str);
    }
    free(str);
    
    char s[256] = "";
    memset(s, 0, 256);
    strncpy(s, "Lu Lu Lu I have some apples, but from C!\n", 256);

    char *tok = strtok(s, " \n");
    while (tok) {
        printf("token: %s\n", tok);
        tok = strtok(NULL, " \n");
    }

    return 0;
}