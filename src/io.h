#ifndef IO_H_GUARD
#define IO_H_GUARD

#include <stdio.h>
typedef char string[128];

enum colors{
	COLOR_RED = 31,
	COLOR_GREEN = 32,
	COLOR_YELLOW = 33,
	COLOR_BLUE = 34
};

typedef enum ioerr {
	IO_EOF = -1,
	IO_SUCCESS = 0,
	IO_OVERFLOW

} ioerr;

void fputc_colored(int c, enum colors color, FILE *out);

void fputs_colored(char *s, enum colors color, FILE *out);

ioerr fread_str(FILE *file, char *out, size_t n);

char *load_file(int fd);

#endif
