/* TASK2.1: alokace a uvolnění paměti z haldy (potřebuje prj2_1.conf) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define BLOCK_SIZE 512
#define ROUNDS 10

int main(void)
{
	for (int i = 1; i <= ROUNDS; i++) {
		char *block = k_malloc(BLOCK_SIZE);

		if (block == NULL) {
			printf("round %d: allocation failed\n", i);
		} else {
			printf("round %d: %d bytes at %p\n", i, BLOCK_SIZE, (void *)block);
			k_free(block);      /* blok se vrací -> příští kolo dostane stejnou adresu */
		}
	}
	return 0;
}
