#ifndef RNG_H_GUARD
#define RNG_H_GUARD

enum {
	RNG_PRIME_MOD = 0x7FFFFFFF,	/*large prime number*/
	RNG_LOG2_MOD = 31,		/* mod = 2^31 - 1*/
	RNG_GENERATOR = 46361		/* primitive root mod 2^31 - 1*/
};

unsigned mlcg31(unsigned *seed);
unsigned unix_true_rd(int *success);
double uniform01(unsigned *seed);
double dist_fn_weighted(long i, long n);
double dist_fn_uniform(long i, long n);
#endif
