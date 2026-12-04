#include <stdio.h>
#include <zephyr/kernel.h>

#define BLOCK_SIZE 512
#define ROUNDS 10

int main(void)
{
	char *ptr;

	for (int round = 1; round <= ROUNDS; round++) {
		ptr = k_malloc(BLOCK_SIZE);
		if (ptr != NULL) {
			printf("round %d: %d bytes at %p\n", round, BLOCK_SIZE, (void *)ptr);
		} else {
			printf("round %d: allocation failed\n", round);
		}
	}
	return 0;
}
