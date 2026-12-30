/* FAULT: a global that only one function uses (Rule 6). Cobra must report it.
 * Cobra can only do so when its helper program, scope_check, is installed. */
#include <stdio.h>

int depth_limit = 5;

int main(void)
{
	printf("%d\n", depth_limit);
	return 0;
}
