#ifndef __KSHELL_H__
#define __KSHELL_H__

#include <fs/path.h>

void kshell_start(void);

int kat(PATH *file);
int kecho(PATH *file, int overwrite, const char *text);

#endif