#include <stdlib.h>

extern void* _malloc(size_t size);
extern void _free(void *ptr);

void* malloc(size_t size) {
    return _malloc(size);
}

void free(void *ptr) {
    if (!ptr) return;
    _free(ptr);
}