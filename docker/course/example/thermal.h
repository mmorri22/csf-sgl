/* thermal.h - average temperature of a spacecraft radiator panel */
#ifndef THERMAL_H
#define THERMAL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_SAMPLES ((size_t)8)

/* Averages count samples (hundredths of a degree C) into *mean_centi.
 * Returns false, and leaves *mean_centi alone, if the inputs are not valid. */
[[nodiscard]] bool thermal_mean(const int16_t *samples, size_t count,
	int32_t *mean_centi);

#endif
