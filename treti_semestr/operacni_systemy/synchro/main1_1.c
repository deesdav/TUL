/* TASK1.1: race condition - sdílený účet bez ochrany (SIMULATE_INTERRUPT 1) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define OPERATIONS 1000
#define AMOUNT 100

/* 1 = k_yield() uprostřed kritické sekce (chyba se projeví vždy)
 * 0 = bez k_yield() (chyba je skrytá, ale pořád tam je) - TASK1.2 */
#define SIMULATE_INTERRUPT 1

long balance = 0;

void change_balance(long amount)
{
	long current = balance;          /* 1. přečtu zůstatek */
#if SIMULATE_INTERRUPT
	k_yield();                       /* tady může běžet druhé vlákno */
#endif
	balance = current + amount;      /* 2. zapíšu nový zůstatek */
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
