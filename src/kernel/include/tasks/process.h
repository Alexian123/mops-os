#ifndef __PROCESS_H__
#define __PROCESS_H__

typedef struct process PROCESS;

PROCESS* process_load(const char *filename);

#endif