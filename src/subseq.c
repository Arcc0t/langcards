#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include "subseq.h"


#ifdef DEBUG_MSG
#include <stdio.h>
#endif

static
size_t max_of3(size_t x, size_t y, size_t z)
{
	size_t res = x;
	if (y > res)
		res = y;
	if (z > res)
		res = z;
	return res;
}
static
void find_answer(size_t first_len, size_t second_len, size_t *dp, char *out)
{
	size_t out_len, i, j, result, mx3;
        memset(out, 0, first_len);
	
	result = dp[first_len * second_len - 1];
        out_len = 0;
        i = second_len - 1;
        j = first_len - 1;
        while (i && j && out_len != result){ 
                mx3 = max_of3(
                                dp[i * first_len + j - 1],
                                dp[(i - 1) * first_len + j],
                                dp[(i - 1) * first_len + j - 1]
                        );
                if (dp[i * first_len + j] > mx3){
                        out[j] = 1;
                        out_len++;
                        j--; i--;
                        continue;
                }

                if (dp[i * first_len + j] == dp[i * first_len + j - 1])
                        j--;
                else
                        i--;

        }
	if (out_len == result)
		return;	

	while (j--)
		if (dp[j] < dp[j + 1]){
			out[j + 1] = 1;
			return;
		}
	out[0] = 1;

}

size_t subseq(char *first, char *second, char *out){
	size_t first_len, second_len;
	size_t *dp;
	size_t i, j, result;
	size_t out_len;
	first_len = strlen(first);
	second_len = strlen(second);
#ifdef DEBUG_MSG
	fputs("DEBUG: declarations done\n", stderr);
#endif

	/* dp[i][j] represents the length of the longest common
	 subsequence of first[0 .. j] and second[0 .. i] substrings
	 */
	dp = calloc(sizeof(size_t), first_len * second_len);

	if (!dp)
		return -1;
	
	/* dp[i][j] = dp[i * first_len + j] */
	dp[0] = first[0] == second[0];
	

#ifdef DEBUG_MSG
	fputs("DEBUG: allocation done\n", stderr);
#endif

	for (i = 1; i < first_len; ++i)
		dp[i] = dp[i - 1] || first[i] == second[0];

	for (i = 1; i < second_len; ++i)
		dp[first_len * i] = dp[first_len * (i - 1)] || first[0] == second[i];

#ifdef DEBUG_MSG
	fputs("DEBUG: initialization done\n", stderr);
#endif

	for (i = 1; i < second_len; ++i){
		for (j = 1; j < first_len; ++j){
			dp[i * first_len + j] = 
				max_of3(
					dp[(i - 1) * first_len + j - 1] + (first[j] == second[i]),
					dp[i * first_len + j - 1],
					dp[(i - 1) * first_len + j]
				);
		}
	}

#ifdef DEBUG_MSG
	fputs("DEBUG: algorithm done\n", stderr);
#endif
	
	result = dp[second_len * first_len - 1];

#ifdef DEBUG_MSG
	fputs("DEBUG: result read\n", stderr);
#endif

	/* filling boolean arrays that shows if
	   symbol of first length is in longest common subsequence */
	find_answer(first_len, second_len, dp, out);

#ifdef DEBUG_MSG
	fputs("DEBUG: answer search done\n", stderr);
#endif

	free(dp);
	return result;


}
