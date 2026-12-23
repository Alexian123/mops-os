#include <mopstd.h>

int _exec(const char *filename, int argc, char **argv);

int exec(const char *filename, int argc, char **argv) {
    if (!filename || argc < 1 || !argv || !*argv) return -1;
    return _exec(filename, argc, argv);
}