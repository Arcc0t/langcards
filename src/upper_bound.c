#include "upper_bound.h"

long upper_bound(long n, double target, double (*monotonic_fn)(long, long))
{
	long left, right, mid;
	left = -1;
	right = n;
	while (right - left > 1){
		/* f(left) < target and f(right) >= target */
		mid = left + ((right - left) >> 1);
		if (monotonic_fn(mid, n) < target)
			left = mid;
		else
			right = mid;
	}
	return right;
}
