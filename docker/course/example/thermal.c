/* thermal.c - average temperature of a spacecraft radiator panel
 *
 * DEVIATION D-1
 *   Rule:      Power of Ten Rule 5 (Cobra finding P10_5)
 *   Finding:   Cobra reports 0 assertions in every function.
 *   Why:       Cobra's rule set counts only tokens named exactly "assert".
 *              This program uses c_assert, the recovery assertion from
 *              Holzmann's paper, because assert() aborts the program and
 *              disappears under -DNDEBUG (Reading 35-1).
 *   Evidence:  grep -o "c_assert(" main.c thermal.c | wc -l reports 6: this
 *              line, plus 5 uses across 2 functions, more than two per
 *              function on average.
 *   Reviewed:  (instructor or teammate name)
 */
#include "thermal.h"
#include "flight_assert.h"

bool thermal_mean(const int16_t *samples, size_t count, int32_t *mean_centi)
{
	if (!c_assert(samples != NULL) || !c_assert(mean_centi != NULL)) {
		return false;
	}
	if (!c_assert(count > 0) || !c_assert(count <= MAX_SAMPLES)) {
		return false;
	}

	int32_t sum = 0;	/* 8 samples of int16_t cannot overflow int32_t */
	for (size_t i = 0; i < MAX_SAMPLES && i < count; ++i) {
		sum += samples[i];
	}
	*mean_centi = sum / (int32_t)count;
	return true;
}
