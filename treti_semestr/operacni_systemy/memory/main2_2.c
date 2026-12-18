/* TASK2.2: únik paměti (memory leak) - k_free() chybí (potřebuje prj2_2.conf) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define BLOCK_SIZE 512
#define ROUNDS 10

int main(void)
{
	for (int i = 1; i <= ROUNDS; i++) {
		char *block = k_malloc(BLOCK_SIZE);

		/* k_malloc() vrací NULL, když paměť došla - vždy to kontroluj */
		if (block == NULL) {
			printf("round %d: allocation failed\n", i);
		} else {
			printf("round %d: %d bytes at %p\n", i, BLOCK_SIZE, (void *)block);
			/* žádné k_free() -> paměť se nikdy nevrátí */
		}
	}
	return 0;
}
