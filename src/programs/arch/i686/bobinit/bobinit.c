#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mopstd.h>


int main(int argc, char **argv) {
    printf("Started bobinit\n");

    // TODO: start and init other userspace stuff

    // Main mission: Ensure mojosh stays alive at all cost!

    // create args
    char **shell_argv = malloc(sizeof(char*) * 2);
    if (!shell_argv) goto halt;
    shell_argv[0] = malloc(sizeof("mojosh.elf"));
    if (!shell_argv[0]) goto halt;
    strcpy(shell_argv[0], "mojosh.elf");
    shell_argv[1] = NULL;

    // launch shell and relaunch it if it dies
    int pid = 0;
    printf("Launching mojosh...\n");
    do {
        pid = exec("0:/mojosh.elf", 1, shell_argv);
        if (pid <= 0) continue;
        proc_bring_to_front(pid);
        await(pid);
        printf("Relaunching mojosh...\n");
    } while (1);
   
halt:
    printf("Unrecoverable error encountered during system init. Please reboot!\n");
    for (;;); // this program should never return
    return 0;
}