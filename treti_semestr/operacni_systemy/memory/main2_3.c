#include <stdio.h>
#include <zephyr/kernel.h>

#define SMALL 256
#define COUNT 12
#define BIG 1024

int main(void)
{
	char *small_blocks[COUNT];
	char *big_block;
	int ok = 0;

	for (int i = 0; i < COUNT; i++) {
		small_blocks[i] = k_malloc(SMALL);
		if (small_blocks[i] != NULL) {
			ok++;
		}
	}
	printf("allocated %d blocks of %d bytes\n", ok, SMALL);

	for (int i = 0; i < COUNT; i += 2) {
		k_free(small_blocks[i]);
		small_blocks[i] = NULL;
	}
	printf("freed every second block: %d bytes free in pieces\n", (ok / 2) * SMALL);

	big_block = k_malloc(BIG);
	if (big_block != NULL) {
		printf("%d bytes in one piece: ok\n", BIG);
	} else {
		printf("%d bytes in one piece: allocation failed\n", BIG);
	}

	for (int i = 1; i < COUNT; i += 2) {
		k_free(small_blocks[i]);
	}
	big_block = k_malloc(BIG);
	if (big_block != NULL) {
		printf("after freeing everything, %d bytes: ok\n", BIG);
	} else {
		printf("after freeing everything, %d bytes: allocation failed\n", BIG);
	}
	return 0;
}
