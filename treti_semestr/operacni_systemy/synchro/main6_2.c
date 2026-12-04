/* TASK6.2: mutex v preruseni (PROTECTION 2) - build s -DCONFIG_ASSERT=y */
#include <stdio.h>
#include <zephyr/kernel.h>

#define WITHDRAWALS 100
#define AMOUNT 100

#define PROTECTION 2

long balance = 0;
int payments = 0;

#if PROTECTION == 1
struct k_spinlock account_lock;
#define LOCK()   k_spinlock_key_t key = k_spin_lock(&account_lock)
#define UNLOCK() k_spin_unlock(&account_lock, key)
#elif PROTECTION == 2
K_MUTEX_DEFINE(account_mutex);
#define LOCK()   k_mutex_lock(&account_mutex, K_FOREVER)
#define UNLOCK() k_mutex_unlock(&account_mutex)
#else
#define LOCK()
#define UNLOCK()
#endif

/* callback časovače běží v PŘERUŠENÍ: pravidelná platba od matky */
void payment(struct k_timer *timer)
{
	LOCK();
	balance += AMOUNT;
	payments++;
	UNLOCK();
}

K_TIMER_DEFINE(payment_timer, payment, NULL);

int main(void)
{
	k_timer_start(&payment_timer, K_MSEC(10), K_MSEC(10));

	/* dcera vybírá peníze ve vlákně */
	for (int i = 0; i < WITHDRAWALS; i++) {
		LOCK();
		long current = balance;
		k_busy_wait(2000);        /* banka 2 ms kontroluje výběr */
		balance = current - AMOUNT;
		UNLOCK();
	}

	k_timer_stop(&payment_timer);
	printf("Payments: %d x %d CZK, withdrawals: %d x %d CZK\n",
	       payments, AMOUNT, WITHDRAWALS, AMOUNT);
	printf("Balance: %ld CZK (expected %ld CZK)\n",
	       balance, (long)(payments - WITHDRAWALS) * AMOUNT);
	return 0;
}
