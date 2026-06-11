#include "io.h"
#include "upper_bound.h"
#include "rng.h"
#include "subseq.h"
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include "main_loop.h"
char **split_to_lines(char *data, size_t *lines)
{
	size_t i;
	char **result;
	size_t fill;

	*lines = 0;
	for (i = 0; data[i]; ++i)
		*lines += (data[i] == '\n');

	result = calloc(sizeof(char *), *lines);
	if (!result)
		return NULL;

	result[0] = data;
	fill = 1;
	for (i = 1; data[i]; ++i){
		if (data[i - 1] == '\n')
			result[fill++] = data + i;

	}
	return result;
}

void delete_lines(char **lines)
{
	free(*lines);
	free(lines);
}

char **init_data(const char *path, size_t *count)
{
	int fd;
	char *data;
	char **lines;

	fd = open(path, O_RDONLY);
	if (fd == -1)
		goto err;

	data = load_file(fd);
	if (!data)
		goto err;
	
	close(fd);

	lines = split_to_lines(data, count);
	if (!lines)
		goto err;
	
	return lines;

err:
	fputs("Critical error! ", stderr);
	perror(path);
	return NULL;
}

void print_subseq(char *answ, char *expected)
{
	size_t i;
	static char is_green[1024];
	
	memset(is_green, 0, sizeof(is_green));
	subseq(answ, expected, is_green);
	for (i = 0; answ[i]; ++i)
		fputc_colored(answ[i], is_green[i]? COLOR_GREEN: COLOR_RED , stdout);
}

long random_index(long n, unsigned *seed, double (*distribution)(long, long))
{
	double p;

	p = uniform01(seed);
	return upper_bound(n, p, distribution);
}

void main_loop(size_t n, char **lines, double (*distribution)(long, long))
{
	string original, translation, usr;
	unsigned seed;
	long index;
	ioerr inerr;
	seed = unix_true_rd(NULL);
	while (1){
		/*TODO: get rid of these horrible sscanfs and handle input normally */
		index = random_index(n, &seed, distribution);
		sscanf(lines[index], "%127s %127s", original, translation);
		fputs_colored(original, COLOR_YELLOW, stdout);
		fputc('\n', stdout);
		inerr = fread_str(stdin, usr, sizeof(string) - 1);
		if (inerr == IO_EOF)
			break;
		fputs("Answer: ", stdout);
		fputs_colored(translation, COLOR_BLUE, stdout);
		fputc('\n', stdout);
		if (usr[0] && usr[0] != '?'){
			fputs("Your answer: ", stdout);
			print_subseq(usr, translation);
			fputc('\n', stdout);
		}
		fputc('\n', stdout);
	}
}

const char *get_exe_dir(void)
{
	enum {BUFSIZE = 512};
	static char buffer[BUFSIZE];
	ssize_t bytes_got;
	char *last_slash;

	bytes_got = readlink("/proc/self/exe", buffer, BUFSIZE);
	if (bytes_got == -1)
		return NULL;
	buffer[bytes_got] = '\0';
	last_slash = strrchr(buffer, '/');
	if (!last_slash)
		return buffer;

	*(last_slash + 1) = '\0';

	return buffer;
	
	
}
