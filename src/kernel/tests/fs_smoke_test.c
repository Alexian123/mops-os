#include <fs/file.h>
#include <status.h>

#include <libk/stdio.h>
#include <libk/string.h>

void run_fs_smoke_test_primary_disk(void) {
    int num_ops = 0;
    int num_fails = 0;

    printf("===Running fs smoke test on primary disk===\n");

    int res = fs_mkdir(path_parse("0:/test"));
    printf("mkdir:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/file.c"));
    printf("touch:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_mkdir(path_parse("0:/test/inner"));
    printf("mkdir:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/test/file"));
    printf("touch:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/test/a.txt"));
    printf("touch:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    fd_t fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_WRITE);
    printf("fopen:%d\n", res);
    if (fd <= 0) {
        ++num_fails;
    }
    ++num_ops;

    szt count = fs_fwrite("Hello, World!", 14, 1, fd);
    printf("fwrite:%d\n", (int)res);;
    if (count != 1) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_fclose(fd);
    printf("fclose:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_copy(path_parse("0:/test/"), path_parse("0:/test_copy"), 0);
    printf("copy:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    struct filestat stat;
    res = fs_lsdir_begin(path_parse("0:/test_copy"));
    printf("lsdir_begin:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    while ((res = fs_lsdir_next(path_parse("0:/test_copy"), &stat)) > 0) {
        printf("lsdir_next:%d\n%s\n", res, stat.name);
        ++num_ops;
    }
    printf("lsdir_next:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_READ);
    printf("fopen:%d\n", res);
    if (fd <= 0) {
        ++num_fails;
    }
    ++num_ops;

    char buf[32];
    memset(buf, 0, 32);
    count = fs_fread(buf, 14, 1, fd);
    printf("fread:%d\n", (int)res);
    if (count != 1) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_fclose(fd);
    printf("fclose:%d\n", res);
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    printf("%s\n", buf);

    printf("===Finished fs smoke test on primary disk===\nPassed: %d/%d\n", num_ops - num_fails, num_ops);
}