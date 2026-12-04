/* TASK4.1: inverze priorit - ucet chranen SEMAFOREM (USE_MUTEX 0) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024

/* nižší číslo = vyšší priorita */
#define PAYMENT_PRIORITY 1
#define BACKUP_PRIORITY 2
#define STATEMENT_PRIORITY 3

#define USE_MUTEX 0

#if USE_MUTEX
K_MUTEX_DEFINE(account_lock);
#define LOCK()   k_mutex_lock(&account_lock, K_FOREVER)
#define UNLOCK() k_mutex_unlock(&account_lock)
#define KIND "mutex"
#else
K_SEM_DEFINE(account_lock, 1, 1);
#define LOCK()   k_sem_take(&account_lock, K_FOREVER)
#define UNLOCK() k_sem_give(&account_lock)
#define KIND "semaphore"
#endif

/* nízká priorita: výpis zamkne účet na 100 ms */
void statement(void *p1, void *p2, void *p3)
{
	LOCK();
	printf("%4lld ms  statement: locked the account\n", k_uptime_get());
	k_busy_wait(100 * 1000);     /* busy_wait: drží procesor */
	printf("%4lld ms  statement: unlocking\n", k_uptime_get());
	UNLOCK();
}

/* střední priorita: záloha potřebuje jen procesor, ne účet */
void backup(void *p1, void *p2, void *p3)
{
	k_msleep(40);
	printf("%4lld ms  backup: started\n", k_uptime_get());
	k_busy_wait(500 * 1000);
	printf("%4lld ms  backup: finished\n", k_uptime_get());
}

/* vysoká priorita: platba kartou musí být rychlá */
void payment(void *p1, void *p2, void *p3)
{
	k_msleep(30);
	int64_t start = k_uptime_get();

	printf("%4lld ms  payment: needs the account\n", start);
	LOCK();
	printf("%4lld ms  payment: done, waited %lld ms\n",
	       k_uptime_get(), k_uptime_get() - start);
	UNLOCK();
}

K_THREAD_DEFINE(statement_tid, STACK_SIZE, statement, NULL, NULL, NULL, STATEMENT_PRIORITY, 0, 0);
K_THREAD_DEFINE(backup_tid, STACK_SIZE, backup, NULL, NULL, NULL, BACKUP_PRIORITY, 0, 0);
K_THREAD_DEFINE(payment_tid, STACK_SIZE, payment, NULL, NULL, NULL, PAYMENT_PRIORITY, 0, 0);

int main(void)
{
	printf("The account is protected by a %s.\n", KIND);
	k_thread_join(statement_tid, K_FOREVER);
	k_thread_join(backup_tid, K_FOREVER);
	k_thread_join(payment_tid, K_FOREVER);
	return 0;
}
