#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/app_memory/app_memdomain.h>
#include <zephyr/sys/libc-hooks.h>

#define STACK_SIZE 1024
#define PRIORITY 5

K_APPMEM_PARTITION_DEFINE(my_part);
K_APP_DMEM(my_part) int secret_number = 42;

K_THREAD_STACK_DEFINE(user_stack, STACK_SIZE);
struct k_thread user_thr;
struct k_mem_domain my_domain;

void user_func(void *p1, void *p2, void *p3)
{
	printf("User thread: trying to change the secret\n");
	secret_number = 0;
	printf("User thread: finished\n");
}

int main(void)
{
	struct k_mem_partition *partitions[] = { &my_part, &z_libc_partition };

	secret_number = 43;
	printf("Kernel thread: secret is %d\n", secret_number);
	k_mem_domain_init(&my_domain, ARRAY_SIZE(partitions), partitions);
	k_thread_create(&user_thr, user_stack, STACK_SIZE, user_func, NULL, NULL, NULL, PRIORITY, K_USER, K_FOREVER);
	k_mem_domain_add_thread(&my_domain, &user_thr);
	k_thread_start(&user_thr);
	k_thread_join(&user_thr, K_FOREVER);
	printf("Kernel thread: secret is now %d\n", secret_number);
	return 0;
}
