#ifndef __LIBC32_MOPSTD_H
#define __LIBC32_MOPSTD_H

enum process_child_state
{
    CHILD_STATE_NONE            = 0,          // no child process
    CHILD_STATE_IDLE            = 1,          // child is idle
    CHILD_STATE_RUNNING         = 2,          // child is running
    CHILD_STATE_TERMINATED      = 3,          // child has terminated
    CHILD_STATE_EXCEPTION       = 4           // child has terminated with exception
};

int exec(const char *filename, int argc, char **argv);
int await(int pid);
void exit(int status);
int proc_list(int *pid_out, int max);
int proc_get_name(int pid, char *name_out, int max_len);
int proc_signal(int pid, int signal);
int proc_get_pid(void);
int proc_bring_to_front(int pid);

#endif