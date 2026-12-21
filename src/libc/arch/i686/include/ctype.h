#ifndef __LIBC32_CTYPE_H
#define __LIBC32_CTYPE_H

int toupper(int c);
int tolower(int c);

int isdigit(int c);
int isspace(int c);
int isblank(int c);
int isalnum(int c);
int isalpha(int c);
int isupper(int c);
int islower(int c);

#endif