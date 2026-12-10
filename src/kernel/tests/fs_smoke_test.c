#include <arch/i686/drivers/vga_text.h>

#include <fs/file.h>
#include <status.h>

#include <libk/string.h>

void run_fs_smoke_test_primary_disk(void) {
    int num_ops = 0;
    int num_fails = 0;

    vga_puts("===Running fs smoke test on primary disk===\n");

    int res = fs_mkdir(path_parse("0:/test"));
    vga_puts("mkdir:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/file.c"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_mkdir(path_parse("0:/test/inner"));
    vga_puts("mkdir:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/test/file"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_touch(path_parse("0:/test/a.txt"));
    vga_puts("touch:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    fd_t fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_WRITE);
    vga_puts("fopen:");
    vga_puti(fd);
    vga_putc('\n');
    if (fd <= 0) {
        ++num_fails;
    }
    ++num_ops;

    szt count = fs_fwrite("Hello, World!", 14, 1, fd);
    vga_puts("fwrite:");
    vga_puti((int)count);
    vga_putc('\n');
    if (count != 1) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_fclose(fd);
    vga_puts("fclose:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_copy(path_parse("0:/test/"), path_parse("0:/test_copy"), 0);
    vga_puts("copy:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    struct filestat stat;
    res = fs_lsdir_begin(path_parse("0:/test_copy"));
    vga_puts("lsdir_begin:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    while ((res = fs_lsdir_next(path_parse("0:/test_copy"), &stat)) > 0) {
        vga_puts("lsdir_next:");
        vga_puti(res);
        vga_putc('\n');
        vga_puts(stat.name);
        vga_putc('\n');
        ++num_ops;
    }
    vga_puts("lsdir_next:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    fd = fs_fopen(path_parse("0:/test/a.txt"), FILE_MODE_READ);
    vga_puts("fopen:");
    vga_puti(fd);
    vga_putc('\n');
    if (fd <= 0) {
        ++num_fails;
    }
    ++num_ops;

    char buf[32];
    memset(buf, 0, 32);
    count = fs_fread(buf, 14, 1, fd);
    vga_puts("fread:");
    vga_puti((int)count);
    vga_putc('\n');
    if (count != 1) {
        ++num_fails;
    }
    ++num_ops;

    res = fs_fclose(fd);
    vga_puts("fclose:");
    vga_puti(res);
    vga_putc('\n');
    if (res != STATUS_OK) {
        ++num_fails;
    }
    ++num_ops;

    vga_puts(buf);
    vga_putc('\n');

    vga_puts("===Finished fs smoke test on primary disk===\n");
    vga_puts("Passed: ");
    vga_puti(num_ops - num_fails);
    vga_putc('/');
    vga_puti(num_ops);
    vga_putc('\n');
}