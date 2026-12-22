#include <mopstd.h>

extern int _exec(const char *filename);

int exec(const char *filename) {
    if (!filename) return -1;
    return _exec(filename);
}