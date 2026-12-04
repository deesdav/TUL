#include <stdio.h>
#include <string.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define BUFFER_SIZE 800
#define PRIORITY 5

K_THREAD_STACK_DEFINE(my_stack, STACK_SIZE);
struct k_thread my_thread;

void worker_func(void *p1, void *p2, void *p3)
{
	volatile char data[BUFFER_SIZE];

	memset((char *)data, 1, BUFFER_SIZE);
	printf("Worker: array of %d bytes, first byte %d\n", BUFFER_SIZE, data[0]);
}

int main(void)
{
	k_thread_create(&my_thread, my_stack, STACK_SIZE, worker_func, NULL, NULL, NULL, PRIORITY, 0, K_NO_WAIT);
	k_thread_join(&my_thread, K_FOREVER);
	printf("Main: worker finished\n");
	return 0;
}
