#include <stdio.h>
#include <zephyr/kernel.h>

#define BLOCKS 4
#define BLOCK_SIZE 32
#define STACK_SIZE 1024
#define PRIORITY 5

K_MEM_SLAB_DEFINE(my_slab, BLOCK_SIZE, BLOCKS, 4);
K_MSGQ_DEFINE(my_queue, sizeof(char *), BLOCKS, 4);

void producer_func(void *p1, void *p2, void *p3)
{
	int id = (int)(intptr_t)p1;
	char *ptr;

	for (int n = 1; n <= 2; n++) {
		k_mem_slab_alloc(&my_slab, (void **)&ptr, K_FOREVER);
		snprintf(ptr, BLOCK_SIZE, "producer %d, round %d", id, n);
		k_msgq_put(&my_queue, &ptr, K_FOREVER);
		k_sleep(K_MSEC(100));
	}
}

K_THREAD_DEFINE(prod0, STACK_SIZE, producer_func, (void *)0, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(prod1, STACK_SIZE, producer_func, (void *)1, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(prod2, STACK_SIZE, producer_func, (void *)2, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(prod3, STACK_SIZE, producer_func, (void *)3, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	char *ptr;

	for (int n = 0; n < 2 * BLOCKS; n++) {
		k_msgq_get(&my_queue, &ptr, K_FOREVER);
		printf("consumer got: %s\n", ptr);
		k_mem_slab_free(&my_slab, ptr);
	}
	return 0;
}
