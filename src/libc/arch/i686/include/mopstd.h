#ifndef __LIBC32_MOPSTD_H
#define __LIBC32_MOPSTD_H

int exec(const char *filename, int argc, char **argv, int run_in_background);
void exit(int status);
int proc_list(unsigned int *pid_out, int max);
int proc_get_name(unsigned int pid, char *name_out, int max_len);
int proc_signal(unsigned int pid, int signal);
unsigned int proc_get_pid(void);
int proc_bring_to_front(unsigned int pid);

#endif