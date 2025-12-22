#include "main_loop.h"
#include "io.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "rng.h"
int main(int argc, char **argv){
        char **lines;
        size_t n;
        size_t i;
        double (*distribution)(long, long);
	string path = {0};

        distribution = dist_fn_uniform;
	if (argc < 2){
		fprintf(stderr, "usage: %s language [options]\n", argv[0]);
		exit(1);
	}

	snprintf(path, sizeof(string) - 1, "languages/%s.txt", argv[1]);

        for (i = 2; i < argc; ++i)
                if (strcmp(argv[i], "-w") == 0 || strcmp(argv[i], "--weighted") == 0){
                        distribution = dist_fn_weighted;
                        break;
                }

        lines = init_data(path, &n);
        if (!lines)
                exit(1);
        main_loop(n, lines, distribution);
        delete_lines(lines);
}

