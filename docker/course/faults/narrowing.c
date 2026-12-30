/* FAULT: a 64-bit float is converted to a 16-bit integer without a cast.
 * This is the Ariane 5 Flight 501 bug. -Wconversion with -Werror must reject it. */
#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
	(void)argv;
	double horizontal_bias = 32768.5 * argc;
	int16_t telemetry = horizontal_bias;
	printf("%d\n", telemetry);
	return 0;
}
