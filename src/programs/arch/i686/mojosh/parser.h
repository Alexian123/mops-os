#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

char** parse_line(const char *line, size_t len, int *argc_out);

#endif