#include <stdio.h>
#include <zephyr/kernel.h>

#define PRODUCERS 4
#define BLOCK_SIZE 32
#define STACK_SIZE 1024
#define PRIORITY 5

K_MEM_SLAB_DEFINE(my_slab, BLOCK_SIZE, PRODUCERS, 4);
K_MSGQ_DEFINE(my_queue, sizeof(char *), PRODUCERS, 4);

K_THREAD_STACK_ARRAY_DEFINE(prod_stacks, PRODUCERS, STACK_SIZE);
struct k_thread prod_threads[PRODUCERS];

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

int main(void)
{
	char *ptr;

	for (int n = 0; n < PRODUCERS; n++) {
		k_thread_create(&prod_threads[n], prod_stacks[n], STACK_SIZE, producer_func, (void *)(intptr_t)n, NULL, NULL, PRIORITY, 0, K_NO_WAIT);
	}
	for (int n = 0; n < 2 * PRODUCERS; n++) {
		k_msgq_get(&my_queue, &ptr, K_FOREVER);
		printf("consumer got: %s (free blocks: %u)\n", ptr, (unsigned int)k_mem_slab_num_free_get(&my_slab));
		k_mem_slab_free(&my_slab, ptr);
	}
	return 0;
}
