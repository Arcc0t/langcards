#ifndef MAIN_LOOP_H_GUARD
#define MAIN_LOOP_H_GUARD

#include <stddef.h>

char **split_to_lines(char *data, size_t *lines);

void delete_lines(char **lines);

char **init_data(const char *path, size_t *count);

void print_subseq(char *answ, char *expected);

long random_index(long n, unsigned *seed, double (*distribution)(long, long));

void main_loop(size_t n, char **lines, double (*distribution)(long, long));

const char *get_exe_dir(void); /* points to data in static memory */

#endif
