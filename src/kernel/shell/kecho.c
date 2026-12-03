#include <shell/kshell.h>
#include <libk/string.h>
#include <fs/file.h>

int kecho(PATH *file, int overwrite, const char *text) {
    if (!file || !text || overwrite < 0 || overwrite > 1) 
        return -1;

    file_mode_t mode = overwrite ? FILE_MODE_WRITE : FILE_MODE_APPEND;
    fd_t fd = fs_fopen(file, mode);
    if (fd <= 0) {
        return -2;
    }

    size_t len = strlen(text);
    if (len > 0) {
        int res = fs_fwrite(text, len, 1, fd);
        if ((size_t)res != 1) {
            return -3;
        }
    }

    return fs_fclose(fd);
}