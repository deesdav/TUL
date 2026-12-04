/* TASK3.2: semafor jako signál "peníze dorazily" */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define PAYMENTS 3
#define AMOUNT 1000

atomic_t balance = ATOMIC_INIT(0);
K_SEM_DEFINE(money_sent, 0, PAYMENTS);   /* začíná na 0 -> dcera musí čekat */

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < PAYMENTS; i++) {
		k_msleep(2000);
		atomic_add(&balance, AMOUNT);
		printf("%6lld ms  mother: sent %d CZK\n", k_uptime_get(), AMOUNT);
		k_sem_give(&money_sent);         /* signál dceři */
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < PAYMENTS; i++) {
		printf("%6lld ms  daughter: waiting for money (sleeping)\n", k_uptime_get());
		k_sem_take(&money_sent, K_FOREVER);
		atomic_sub(&balance, AMOUNT);
		printf("%6lld ms  daughter: withdrew %d CZK, balance %ld CZK\n",
		       k_uptime_get(), AMOUNT, (long)atomic_get(&balance));
	}
}

K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Done.\n");
	return 0;
}
