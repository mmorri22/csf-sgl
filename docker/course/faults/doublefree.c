/* FAULT: the same block is freed twice. gcc -fanalyzer must reject it. */
#include <stdlib.h>

int main(void)
{
	int *command = malloc(sizeof(*command));
	if (command == NULL) {
		return 2;
	}
	*command = 1;
	free(command);
	free(command);
	return 0;
}
