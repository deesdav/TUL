#include <stdio.h>
#include <zephyr/kernel.h>

#define BLOCKS 1
#define BLOCK_SIZE 32
#define STACK_SIZE 1024
#define PRIORITY 5

K_MEM_SLAB_DEFINE(my_slab, BLOCK_SIZE, BLOCKS, 4);
K_MSGQ_DEFINE(my_queue, sizeof(char *), BLOCKS, 4);

void producer_func(void *p1, void *p2, void *p3)
{
	char *ptr = NULL;

	for (int n = 1; n <= 2; n++) {
		k_mem_slab_alloc(&my_slab, (void **)&ptr, K_FOREVER);
		snprintf(ptr, BLOCK_SIZE, "producer, message %d", n);
		k_msgq_put(&my_queue, &ptr, K_FOREVER);
		k_sleep(K_MSEC(100));
	}
}

K_THREAD_DEFINE(producer_id, STACK_SIZE, producer_func, NULL, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	char *ptr;

	for (int n = 0; n < 2; n++) {
		k_msgq_get(&my_queue, &ptr, K_FOREVER);
		printf("consumer got: %s\n", ptr);
		k_mem_slab_free(&my_slab, ptr);
	}
	return 0;
}
