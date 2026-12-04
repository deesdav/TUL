#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5

int secret_number = 42;

K_THREAD_STACK_DEFINE(user_stack, STACK_SIZE);
struct k_thread user_thr;

void user_func(void *p1, void *p2, void *p3)
{
	printf("User thread: trying to change the secret\n");
	secret_number = 0;
	printf("User thread: finished\n");
}

int main(void)
{
	secret_number = 43;
	printf("Kernel thread: secret is %d\n", secret_number);
	k_thread_create(&user_thr, user_stack, STACK_SIZE, user_func, NULL, NULL, NULL, PRIORITY, K_USER, K_NO_WAIT);
	k_thread_join(&user_thr, K_FOREVER);
	printf("Kernel thread: secret is still %d\n", secret_number);
	return 0;
}
