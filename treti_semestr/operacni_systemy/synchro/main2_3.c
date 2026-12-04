/* TASK2.3: zůstatek chráněný mutexem */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define OPERATIONS 1000
#define AMOUNT 100

long balance = 0;
K_MUTEX_DEFINE(account_mutex);

void change_balance(long amount)
{
	k_mutex_lock(&account_mutex, K_FOREVER);   /* začátek kritické sekce */

	long current = balance;
	k_yield();      /* druhé vlákno zkusí zamknout, ale musí čekat */
	balance = current + amount;

	k_mutex_unlock(&account_mutex);            /* konec kritické sekce */
}

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(AMOUNT);
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < OPERATIONS; i++) {
		change_balance(-AMOUNT);
	}
}

K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Balance: %ld CZK (expected 0 CZK)\n", balance);
	return 0;
}
