#include "io.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

void fputc_colored(int c, enum colors color, FILE *out)
{
	fprintf(out, "\033[%dm%c\033[0m", color, c); 
}

void fputs_colored(char *s, enum colors color, FILE *out)
{
	fprintf(out, "\033[%dm%s\033[0m", color, s);
}

ioerr fread_str(FILE *file, char *out, size_t n)
{
	size_t i;
	int c;

	c = EOF;
	memset(out, 0, n);
	for (i = 0; i < n; ++i){
		c = fgetc(file);
		if (c == '\n')
			return IO_SUCCESS;
		if (c == EOF)
			return IO_EOF;
		out[i] = c;
	}
	while (c != '\n' && c != EOF)
		c = fgetc(file);

	return IO_OVERFLOW;
}

char *load_file(int fd)
{
	size_t cap;
	struct stat statbuf;
	char *res;
	char *offset;
	size_t bytes_left;
	int read_res;
	if(fstat(fd, &statbuf) == -1) 
		return NULL;
	cap = statbuf.st_size;
	res = calloc(1, cap + 1);
	if (!res)
		return NULL;
	bytes_left = cap;
	offset = res;
	while ((read_res = read(fd, offset, bytes_left)) > 0){
		bytes_left -= read_res;
		offset += read_res;
	}
	return res;
	
}
