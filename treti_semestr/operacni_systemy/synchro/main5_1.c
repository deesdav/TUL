/* TASK5.1: deadlock při dvou vzájemných převodech.
 * LOCK_ORDERING 0 = deadlock, 1 = opraveno (vždy nejdřív účet s nižším číslem) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define TRANSFERS 1000

#define LOCK_ORDERING 0

struct account {
	int number;
	long balance;
	struct k_mutex lock;
};

struct account mother_account = { .number = 1, .balance = 100000 };
struct account daughter_account = { .number = 2, .balance = 100000 };

void transfer(struct account *from, struct account *to, long amount)
{
	struct account *first = from;
	struct account *second = to;

#if LOCK_ORDERING
	if (from->number > to->number) {
		first = to;
		second = from;
	}
#endif

	k_mutex_lock(&first->lock, K_FOREVER);
	k_yield();                              /* druhé vlákno zamkne svůj první účet */
	k_mutex_lock(&second->lock, K_FOREVER);

	from->balance -= amount;
	to->balance += amount;

	k_mutex_unlock(&second->lock);
	k_mutex_unlock(&first->lock);
}

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < TRANSFERS; i++) {
		transfer(&mother_account, &daughter_account, 1);
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < TRANSFERS; i++) {
		transfer(&daughter_account, &mother_account, 1);
	}
}

/* vlákna startují o 100 ms později, až main inicializuje mutexy */
K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 100);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 100);

int main(void)
{
	k_mutex_init(&mother_account.lock);
	k_mutex_init(&daughter_account.lock);

	if (k_thread_join(mother_tid, K_SECONDS(3)) != 0 ||
	    k_thread_join(daughter_tid, K_SECONDS(3)) != 0) {
		printf("The transfers did not finish in time - deadlock?\n");
		return 0;
	}
	printf("Mother: %ld CZK, daughter: %ld CZK\n",
	       mother_account.balance, daughter_account.balance);
	return 0;
}
