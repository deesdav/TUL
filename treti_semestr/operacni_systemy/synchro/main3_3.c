/* TASK3.3: čekání na podmínku (zůstatek >= 400) pomocí condition variable */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define PAYMENTS 5
#define AMOUNT 100
#define NEEDED 400

long balance = 0;
K_MUTEX_DEFINE(account_mutex);
K_CONDVAR_DEFINE(balance_changed);

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < PAYMENTS; i++) {
		k_msleep(1000);
		k_mutex_lock(&account_mutex, K_FOREVER);
		balance += AMOUNT;
		printf("%6lld ms  mother: sent %d CZK, balance %ld CZK\n",
		       k_uptime_get(), AMOUNT, balance);
		k_condvar_signal(&balance_changed);   /* vzbudí dceru */
		k_mutex_unlock(&account_mutex);
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	k_mutex_lock(&account_mutex, K_FOREVER);
	/* while, ne if: po probuzení je nutné podmínku ověřit znovu */
	while (balance < NEEDED) {
		printf("%6lld ms  daughter: %ld CZK is not enough, waiting\n",
		       k_uptime_get(), balance);
		/* během čekání se mutex uvolní, po probuzení se zase zamkne */
		k_condvar_wait(&balance_changed, &account_mutex, K_FOREVER);
	}
	balance -= NEEDED;
	printf("%6lld ms  daughter: withdrew %d CZK, balance %ld CZK\n",
	       k_uptime_get(), NEEDED, balance);
	k_mutex_unlock(&account_mutex);
}

K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Done, balance %ld CZK.\n", balance);
	return 0;
}
