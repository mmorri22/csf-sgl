#include <stdio.h>
#include <stdlib.h>
void fill(int buf[], int count)
{
	for (int i = 0; i <= count; i++) {
		buf[i] = 0;
	}
}
int main(int argc, char *argv[])
{
	int buf[8];
	fill(buf, (argc > 1) ? (int)strtol(argv[1], NULL, 10) : 7);
	printf("%d\n", buf[0]);
	return 0;
}
