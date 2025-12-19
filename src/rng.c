#include "rng.h"
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <assert.h>

/* x mod 2^n - 1 */
static 
unsigned mod2pownm1(long x, unsigned n)
{
	long q, r, mod, res;
	mod = (1 << n) - 1;
	r = x & mod;
	q = x >> n;
	res = q + r;
	res =  res < mod? res: res - mod;
	assert(0 <= res && res < mod);
	return res;
}

unsigned mlcg31(unsigned *seed)
{
	*seed = mod2pownm1(1L * *seed * RNG_GENERATOR, RNG_LOG2_MOD);
	return *seed;
}

unsigned unix_true_rd(int *success)
{
	char buf[sizeof(unsigned)];
	int fd, count; 
	unsigned result = 0;
	fd = open("/dev/urandom", O_RDONLY);
	if (fd < 0){
		if (success)
			*success = 0;
		return time(0);
	}
	if(read(fd, buf, sizeof(buf)) <= 0){
		if(success)
			*success = 0;
		return time(0);
	}
	memcpy(&result, buf, sizeof(buf));
	close(fd);
	if (success)
		*success = 1;
	return result;

}

double uniform01(unsigned *seed)
{
	return 1.0 * mlcg31(seed) / RNG_PRIME_MOD;
}

double dist_fn_weighted(long i, long n)
{
	/* Pr{X = i} = (n - i) / (1 + ... + n) */
	/* returns (Pr{X = 0} + ... + Pr{X = i}  */
	assert(i < n);
	return (2.0 * n + i) * (i + 1.0) / ((n + 1.0) * n);
}

double dist_fn_uniform(long i, long n)
{
	assert(i < n);
	return (i + 1.0) / n;
}
