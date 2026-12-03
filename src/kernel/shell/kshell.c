// #include <shell/kshell.h>
// #include <libk/string.h>
// #include <libk/stdlib.h>
// #include <drivers/vga_text.h>
// #include <fs/file.h>
// #include <utils.h>

// #define EXEC_CONTINUE        1
// #define EXEC_SUCCESS         0
// #define EXEC_EXIT           -100
// #define EXEC_ERR_GENERAL    -2

// #define MAX_INPUT_LEN  (PATH_MAX_LEN + 32)

// static char working_dir[PATH_MAX_LEN + 1] = "";
// static PATH *working_dir_path = NULL;
// static char input_buffer[MAX_INPUT_LEN] = "";
// static char int_str[16] = "";

// static int _kshell_get_input(void);
// static int _kshell_execute(void);
// static int _kshell_execute_no_args(const char *cmd);
// static int _kshell_execute_1_arg(const char *cmd, const char *arg1);
// static int _kshell_execute_2_args(const char *cmd, const char *arg1, const char *arg2);
// static int _kshell_execute_3_args(const char *cmd, const char *arg1, const char *arg2, const char *arg3);
// static void _kshell_print_help(void);
// static PATH* _kshell_parse_path(const char *path);

// void kshell_start(void) {
//     snprintf(working_dir, PATH_MAX_LEN, "0:/");
//     working_dir_path = path_parse(working_dir);
//     if (!working_dir_path) {
//         panic("Root dir path error");
//     }

//     int res = 0;
//     for (;;) {
//         res = _kshell_get_input();

//         if (res != 0) {
//             vga_puts("Error: input error\n");
//             continue;
//         }

//         res = _kshell_execute();

//         if (res == EXEC_EXIT) {
//             vga_puts("\nGoodbye!\n");
//             break;
//         }

//         if (res < 0) {
//             memset(int_str, 0, sizeof(int_str));
//             itoa(int_str, res);
//             vga_putc("[");
//             vga_puts(int_str);
//             vga_putc("]");
//         }
//     }

//     panic("Shell terminated");
// }

// static int _kshell_get_input(void) {
//     memset(input_buffer, 0, MAX_INPUT_LEN);
//     vga_puts("(pugfs ");
//     vga_puts(working_dir);
//     vga_puts(")> ");

//     // check if the entire line was read
//     size_t len = strlen(input_buffer);

//     if (len > 0 && input_buffer[len - 1] == '\n') {
//         input_buffer[len - 1] = '\0';
//     } else {
//         // no newline: input might be too long
//         int c;
//         while ((c = getchar()) != '\n' && c != 0);

//         if (len == MAX_INPUT_LEN - 1)
//             return -2; // input too long
//     }

//     return 0;
// }

// static int _kshell_execute(void) {
//     char *command = strtok(input_buffer, " \t");
//     if (!command) return EXEC_SUCCESS;
//     char *arg1 = strtok(NULL, " \t");
//     char *arg2 = strtok(NULL, " \t");
//     char *arg3 = strtok(NULL, " \t");
//     //char *arg4 = strtok(NULL, " \t");
//     int res = 0;

//     // 0 args commands
//     res = _kshell_execute_no_args(command);
//     if (res <= 0) return res;

//     // 1 arg commands
//     res = _kshell_execute_1_arg(command, arg1);
//     if (res <= 0) return res;

//     // 2 args commands
//     res = _kshell_execute_2_args(command, arg1, arg2);
//     if (res <= 0) return res;
    
//     // 3 args commands
//     res = _kshell_execute_3_args(command, arg1, arg2, arg3);
//     if (res <= 0) return res;

//     if (res == EXEC_CONTINUE) {
//         vga_puts("Unknown command: ");
//         vga_puts(command);
//         vga_puts("\nType 'help' for a list of available commands\n");
//     }

//     return res;
// }


// static int _kshell_execute_no_args(const char *cmd) {
//     if (STREQ(cmd, "exit")) {
//         return EXEC_EXIT;
//     } else if (STREQ(cmd, "help")) {
//         _kshell_print_help();
//         return EXEC_SUCCESS;
//     }
//     return EXEC_CONTINUE;
// }

// static int _kshell_execute_1_arg(const char *cmd, const char *arg1) {
//     if (STREQ(cmd, "touch")) {
//         if (!arg1) {
//             printf("Usage: touch <filepath>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res = fs_touch(p);
//             path_destroy(p);
//             return res;
//         }
//     } else if (STREQ(cmd, "del")) {
//         if (!arg1) {
//             printf("Usage: del <filepath>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res =  fs_delete(p);
//             path_destroy(p);
//             return res;
//         }
//     } else if (STREQ(cmd, "mkdir")) {
//         if (!arg1) {
//             printf("Usage: mkdir <dirpath>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res = fs_mkdir(p);
//             path_destroy(p);
//             return res;
//         }
//     } else if (STREQ(cmd, "rmdir")) {
//         if (!arg1) {
//             printf("Usage: rmdir <dirpath>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res = fs_rmdir(p);
//             path_destroy(p);
//             return res;
//         }
//     } else if (STREQ(cmd, "ls")) {
//         if (!arg1) {
//             arg1 = working_dir;
//         }

//         PATH *p = _kshell_parse_path(arg1);
//         if (!p) return EXEC_ERR_GENERAL;

//         int res = fs_lsdir_begin(p);
//         if (res < 0) {
//             path_destroy(p);
//             return res;
//         }

//         // print the entries
//         struct filestat stat;
//         char creation_time[32], access_time[32];
//         while ((res = fs_lsdir_next(p, &stat)) == 1) {
//             memset(int_str, 0, sizeof(int_str));
//             itoa(int_str, stat.flags);
//             vga_puts(int_str);
//             vga_putc(' ');

//             memset(int_str, 0, sizeof(int_str));
//             itoa(int_str, stat.size);
//             vga_puts(int_str);
//             vga_putc('\t');

//             memset(int_str, 0, sizeof(int_str));
//             itoa(int_str, stat.creation_time);
//             vga_puts(int_str);
//             vga_putc('\t');

//             memset(int_str, 0, sizeof(int_str));
//             itoa(int_str, stat.last_access_time);
//             vga_puts(int_str);
//             vga_putc('\t');

//             vga_putc(stat.type == FILE_TYPE_REGULAR ? 'F' : 'D');
//             vga_putc(' ');

//             vga_puts(stat.name);
//             vga_putc('\n');
//         }
//         path_destroy(p);
//         if (res < 0) {
//             return res;
//         }
        
//         return EXEC_SUCCESS;
//     } else if (STREQ(cmd, "cd")) {
//         if (!arg1) {
//             return EXEC_SUCCESS;
//         }

//         PATH *p = NULL;
//         if (STREQ(arg1, "..")) { 
//             // handle "cd .."
//             p = path_get_parent_path(working_dir_path);
//         } else {
//             // create new path either absolute or relative to working dir
//             p = _kshell_parse_path(arg1);
//         }
//         if (!p) return EXEC_ERR_GENERAL;
        
//         // check if new path points to a valid dir
//         int res = fs_lsdir_begin(p); // lsdir_begin is suitable for this :)
//         if (res < 0) { // failed to cd
//             path_destroy(p);
//             return res;
//         }

//         // delete old path and replace with new
//         path_destroy(working_dir_path);
//         working_dir_path = p;

//         // update string buffer
//         path_to_string(p, working_dir);

//         return EXEC_SUCCESS;
//     } else if (STREQ(cmd, "cat")) {
//         if (!arg1) {
//             printf("Usage: cat <filepath>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res = kat(p);
//             path_destroy(p);
//             return res;
//         }
//     }
//     return EXEC_CONTINUE;
// }

// static int _kshell_execute_2_args(const char *cmd, const char *arg1, const char *arg2) {
//     if (STREQ(cmd, "trunc")) {
//         if (!arg1 || !arg2) {
//             printf("Usage: trunc <filepath> <newsize>\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             uint32_t new_size = 0;
//             sscanf(arg2, "%u", &new_size);
//             PATH *p = _kshell_parse_path(arg1);
//             if (!p) return EXEC_ERR_GENERAL;
//             int res = fs_truncate(p, new_size);
//             path_destroy(p);
//             return res;
//         }
//     }
//     return EXEC_CONTINUE;
// }

// static int _kshell_execute_3_args(const char *cmd, const char *arg1, const char *arg2, const char *arg3) {
//     if (STREQ(cmd, "mv")) {
//         if (!arg1 || !arg2) {
//             printf("Usage: mv <src> <dst> [-f]\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *psrc = _kshell_parse_path(arg1);
//             if (!psrc) return EXEC_ERR_GENERAL;
//             PATH *pdst = _kshell_parse_path(arg2);
//             if (!pdst) {
//                 path_destroy(psrc);
//                 return EXEC_ERR_GENERAL;
//             }

//             int res = EXEC_ERR_GENERAL;
//             if (!arg3) {
//                 res = fs_move(psrc, pdst, 0);
//             } else if (STREQ(arg3, "-f")) {
//                 res = fs_move(psrc, pdst, 1);
//             } else {
//                 printf("Usage: mv <src> <dst> [-f]\n");
//             }

//             path_destroy(psrc);
//             path_destroy(pdst);
//             return res;
//         }
//     } else if (STREQ(cmd, "cp")) {
//         if (!arg1 || !arg2) {
//             printf("Usage: cp <src> <dst> [-f]\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             PATH *psrc = _kshell_parse_path(arg1);
//             if (!psrc) return EXEC_ERR_GENERAL;
//             PATH *pdst = _kshell_parse_path(arg2);
//             if (!pdst) {
//                 path_destroy(psrc);
//                 return EXEC_ERR_GENERAL;
//             }

//             int res = EXEC_ERR_GENERAL;
//             if (!arg3) {
//                 res = fs_copy(psrc, pdst, 0);
//             } else if (STREQ(arg3, "-f")) {
//                 res = fs_copy(psrc, pdst, 1);
//             } else {
//                 printf("Usage: cp <src> <dst> [-f]\n");
//             }

//             path_destroy(psrc);
//             path_destroy(pdst);
//             return res;
//         }
//     } else if (STREQ(cmd, "echo")) {
//         if (!arg1 || (!arg2 && arg3) || (arg2 && !arg3)) {
//             printf("Usage: echo <text> [>/>> outputfile]\n");
//             return EXEC_ERR_GENERAL;
//         } else {
//             if (arg2 && arg3) {
//                 PATH *p = _kshell_parse_path(arg3);
//                 if (!p) return EXEC_ERR_GENERAL;

//                 int overwrite = -1;
//                 if (STREQ(arg2, ">")) {
//                     overwrite = 1;
//                 } else if (STREQ(arg2, ">>")) {
//                     overwrite = 0;
//                 } else {
//                     printf("Usage: echo <text> [>/>> outputfile]\n");
//                     return EXEC_ERR_GENERAL;
//                 }

//                 int res = kecho(p, overwrite, arg1);
//                 path_destroy(p);
//                 return res;
//             }

//             printf("%s\n", arg1);
//             return EXEC_SUCCESS;
//         }
//     }
//     return EXEC_CONTINUE;
// }

// static void _kshell_print_help(void) {
//     printf("Avaliable commands:\n");
//     printf("exit\ntouch\ndel\nmkdir\nrmdir\nls\ntrunc\nmv\ncp\ncd\ncat\necho\n\n");
// }

// static PATH* _kshell_parse_path(const char *path) {
//     if (path_is_valid(path)) {
//         return path_parse(path);
//     }
//     return path_parse_relative(working_dir_path, path);
// }