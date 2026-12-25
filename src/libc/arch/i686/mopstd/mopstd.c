#include <mopstd.h>

#define CHILD_STATE_INVALID     0          // process is invalid
#define CHILD_STATE_CHILDFREE   1        // process has no child
#define CHILD_STATE_RUNNING     2          // process has child and it is running
#define CHILD_STATE_TERMINATED  3       // process has child and it terminated
#define CHILD_STATE_EXCEPTION   4         // process has child and it terminated with exception

extern int _exec(const char *filename, int argc, char **argv, int run_in_background);
extern int _get_child_state(void);
extern int _get_child_exit_code(void);
extern void _exit(int status);

int exec(const char *filename, int argc, char **argv, int run_in_background) {
    if (!filename || argc < 1 || !argv || !*argv) return -1;

    int ret_code = _exec(filename, argc, argv, run_in_background);
    if (ret_code < 0) {
        // process failed to start
        return ret_code;
    }

    if (run_in_background) {
        return 0;
    }

    // keep reading the process state until termination or error
    int proc_state = CHILD_STATE_INVALID;
    while ((proc_state = _get_child_state()) == CHILD_STATE_RUNNING);

    // read process exit code
    int exit_code = _get_child_exit_code();

    switch (proc_state) {
        case CHILD_STATE_TERMINATED:
            break;   // process terminated normally, so exit_code is valid

        case CHILD_STATE_EXCEPTION:
            // exit_code is the exception number (>=0)
            // actual return code will be -1000 - exit_code
            return -1000 - exit_code;

        default:
            exit_code = -999; // generic code for unknwon error
    }

    return exit_code;
}

void exit(int status) {
    _exit(status);
}