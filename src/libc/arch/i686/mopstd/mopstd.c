#include <mopstd.h>

extern int _exec(const char *filename, int argc, char **argv);
extern int _proc_query_child(int pid, int *exit_code_out);
extern void _exit(int status);
extern int _proc_list(int *pid_out, int max);
extern int _proc_get_name(int pid, char *name_out, int max_len);
extern int _proc_signal(int pid, int signal);
extern int _proc_get_pid(void);
extern int _proc_bring_to_front(int pid);

int exec(const char *filename, int argc, char **argv) {
    if (!filename || argc < 1 || !argv || !*argv) return -1;
    return _exec(filename, argc, argv);
}

int await(int pid) {
    if (pid <= 0) return -999;

    // keep querying the child process until termination or error
    int proc_state = CHILD_STATE_NONE;
    int exit_code = 0;
    while ((proc_state = _proc_query_child(pid, &exit_code)) == CHILD_STATE_RUNNING);

    // check termination reason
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

int proc_list(int *pid_out, int max) {
    if (!pid_out || max <= 0)
        return -1;
    return _proc_list(pid_out, max);
}

int proc_get_name(int pid, char *name_out, int max_len) {
    if (!name_out || max_len <= 0) return -1;
    return _proc_get_name(pid, name_out, max_len);
}

int proc_signal(int pid, int signal) {
    if (signal < 0) return -1;
    return _proc_signal(pid, signal); 
}

int proc_get_pid(void) {
    return _proc_get_pid();
}

int proc_bring_to_front(int pid) {
    return _proc_bring_to_front(pid);
}