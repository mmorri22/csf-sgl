/* NOT A FAULT: Intel and AMD only. Built with -mfpmath=387, double arithmetic is
 * done in the x87 unit's 80-bit registers (FLT_EVAL_METHOD 2), so a loop with no
 * volatile measures long double's epsilon instead of DBL_EPSILON. This is the
 * effect in Homework 9, Extra Credit B. */
#include <float.h>
#include <stdio.h>

int main(void)
{
	double epsilon = 1.0;
	int halvings = 0;

	while (1.0 + epsilon / 2.0 != 1.0) {
		epsilon = epsilon / 2.0;
		halvings++;
	}

	printf("x87 double: %d halvings, FLT_EVAL_METHOD %d\n", halvings, (int)FLT_EVAL_METHOD);
	if (FLT_EVAL_METHOD == 2 && halvings == LDBL_MANT_DIG - 1) {
		printf("x87 carries double arithmetic at 64-bit precision\n");
		return 0;
	}
	printf("x87 did NOT carry extra precision\n");
	return 1;
}
