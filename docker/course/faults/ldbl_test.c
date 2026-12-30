/* NOT A FAULT: checks that long double behaves as this processor's format says,
 * using the halving experiment from Reading 33-1 and Homework 9.
 *   Intel and AMD: x87 80-bit extended precision, 64-bit significand
 *   ARM (Apple M-series): IEEE 754 quad precision, 113-bit significand
 * An emulated processor (valgrind, or Docker emulating Intel on a Mac) can get
 * this wrong, which is why it is checked. */
#include <float.h>
#include <stdio.h>

int main(void)
{
	volatile long double epsilon = 1.0L;
	volatile long double sum = 2.0L;
	int halvings = 0;

	while (sum != 1.0L) {
		epsilon = epsilon / 2.0L;
		sum = 1.0L + epsilon / 2.0L;
		halvings++;
	}

	printf("long double: %d halvings, epsilon %.10Le, LDBL_EPSILON %.10Le\n",
		halvings, (long double)epsilon, LDBL_EPSILON);
	if (epsilon != LDBL_EPSILON || halvings != LDBL_MANT_DIG - 1) {
		printf("long double does NOT match its %d-bit significand\n", LDBL_MANT_DIG);
		return 1;
	}
	if (LDBL_MANT_DIG == 64) {
		printf("long double is x87 extended precision (64-bit significand)\n");
	} else if (LDBL_MANT_DIG == 113) {
		printf("long double is IEEE quad precision (113-bit significand)\n");
	} else {
		printf("long double has a %d-bit significand\n", LDBL_MANT_DIG);
	}
	return 0;
}
