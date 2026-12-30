/* FAULT: the packet is never freed. LeakSanitizer and valgrind must report it. */
#include <stdio.h>
#include <stdlib.h>

static unsigned char *new_packet(size_t length)
{
	return calloc(length, 1);
}

int main(int argc, char *argv[])
{
	(void)argv;
	unsigned char *packet = new_packet((size_t)argc * 64);
	if (packet == NULL) {
		return 2;
	}
	printf("first byte %u\n", (unsigned)packet[0]);
	packet = NULL;
	return packet != NULL;
}
