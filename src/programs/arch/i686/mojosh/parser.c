#include "parser.h"

#include <ctype.h>
#include <stdlib.h>

#define MAX_ARGS        16
#define MAX_ARG_LEN     128

char **parse_line(const char *line, size_t len, int *argc_out) {
    if (argc_out)
        *argc_out = 0;

    if (!line || !argc_out)
        return NULL;

    char **argv = malloc((MAX_ARGS + 1) * sizeof(char*));
    if (!argv)
        return NULL;

    int argc = 0;
    char *arg = NULL;
    int arg_len = 0;
    int arg_started = 0;
    char quote = 0;

    for (size_t i = 0; i < len; ++i) {
        char c = line[i];

        if (c == '\0')
            break;

    if (c == '\'' || c == '"') {
        if (!quote) {
            // finish the previous unquoted argument
            if (arg_started) {
                arg[arg_len] = '\0';
                argv[argc++] = arg;
                arg = NULL;
                arg_started = 0;
                arg_len = 0;
            }

            if (argc >= MAX_ARGS)
                goto error;

            // start a new quoted argument
            quote = c;
            arg = malloc(MAX_ARG_LEN);
            if (!arg)
                goto error;

            arg_len = 0;
            arg_started = 1;
            continue;
        }

        if (c == quote) {
            // finish the quoted argument immediately
            arg[arg_len] = '\0';
            argv[argc++] = arg;
            arg = NULL;
            arg_started = 0;
            arg_len = 0;

            quote = 0;
            continue;
        }
    }

        if (!quote && isspace((unsigned char)c)) {
            if (arg_started) {
                arg[arg_len] = '\0';
                argv[argc++] = arg;
                arg = NULL;
                arg_started = 0;
                arg_len = 0;
            }

            continue;
        }

        if (!arg_started) {
            if (argc >= MAX_ARGS)
                goto error;

            arg = malloc(MAX_ARG_LEN);
            if (!arg)
                goto error;

            arg_len = 0;
            arg_started = 1;
        }

        if (arg_len >= MAX_ARG_LEN - 1)
            goto error;

        arg[arg_len++] = c;
    }

    if (quote)
        goto error;

    if (arg_started) {
        arg[arg_len] = '\0';
        argv[argc++] = arg;
        arg = NULL;
    }

    argv[argc] = NULL;
    *argc_out = argc;

    return argv;

error:
    free(arg);

    for (int i = 0; i < argc; ++i)
        free(argv[i]);

    free(argv);
    return NULL;
}
