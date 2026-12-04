/* TASK2.2: čekání na mutex vs. vzdání se (K_NO_WAIT / K_FOREVER) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define VISITS 3

/* Zkus změnit na K_FOREVER a porovnej výstup. */
#define LOCK_TIMEOUT K_NO_WAIT

K_MUTEX_DEFINE(account_mutex);

void visit(const char *name, int hold_ms)
{
	for (int i = 0; i < VISITS; i++) {
		printf("%6lld ms  %s: trying to lock the account\n", k_uptime_get(), name);

		if (k_mutex_lock(&account_mutex, LOCK_TIMEOUT) == 0) {
			printf("%6lld ms  %s: got the account\n", k_uptime_get(), name);
			k_msleep(hold_ms);      /* schválně dlouho, ať je vidět čekání */
			printf("%6lld ms  %s: done, unlocking\n", k_uptime_get(), name);
			k_mutex_unlock(&account_mutex);
		} else {
			printf("%6lld ms  %s: account busy, coming back later\n",
			       k_uptime_get(), name);
		}
		k_msleep(700);
	}
}

void mother(void *p1, void *p2, void *p3)   { visit("mother  ", 2000); }
void daughter(void *p1, void *p2, void *p3) { visit("daughter", 500); }

/* dcera startuje o 100 ms později, aby měla matka náskok */
K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 100);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("All visits finished.\n");
	return 0;
}
