/* main.c - prints the average temperature of one radiator panel */
#include <stdio.h>
#include <stdlib.h>

#include "thermal.h"
#include "flight_assert.h"

int main(void)
{
	const int16_t panel[MAX_SAMPLES] = {
		-1250, -1225, -1200, -1210, -1190, -1205, -1215, -1225 };
	int32_t mean = 0;

	if (!thermal_mean(panel, MAX_SAMPLES, &mean)) {
		fprintf(stderr, "ERROR: invalid thermal samples\n");
		return EXIT_FAILURE;
	}

	/* The mean of int16_t samples must itself fit in an int16_t */
	if (!c_assert(mean >= INT16_MIN && mean <= INT16_MAX)) {
		return EXIT_FAILURE;
	}

	printf("Radiator panel mean: %.2f C\n", (double)mean / 100.0);
	return EXIT_SUCCESS;
}
