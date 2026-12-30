#include <stdio.h>
#include <limits.h>
int wraps(int x) { return x + 1 < x; }
int main(void)
{
	volatile int x = INT_MAX;
	printf("%d\n", wraps(x));
	return 0;
}
