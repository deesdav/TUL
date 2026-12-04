#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5

K_THREAD_STACK_DEFINE(stack_a, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack_b, STACK_SIZE);
struct k_thread thread_a, thread_b;

void empty_func(void *p1, void *p2, void *p3)
{
}

void printing_func(void *p1, void *p2, void *p3)
{
	printf("Printing thread: %d cats and %d dogs\n", 2, 4);
}

void show_stack(const char *name, struct k_thread *t)
{
	size_t unused = 0;

	k_thread_stack_space_get(t, &unused);
	printf("%-8s used %4u of %d bytes\n", name, (unsigned int)(STACK_SIZE - unused), STACK_SIZE);
}

int main(void)
{
	k_thread_create(&thread_a, stack_a, STACK_SIZE, empty_func, NULL, NULL, NULL, PRIORITY, 0, K_NO_WAIT);
	k_thread_create(&thread_b, stack_b, STACK_SIZE, printing_func, NULL, NULL, NULL, PRIORITY, 0, K_NO_WAIT);
	k_thread_join(&thread_a, K_FOREVER);
	k_thread_join(&thread_b, K_FOREVER);
	show_stack("empty", &thread_a);
	show_stack("printing", &thread_b);
	return 0;
}
