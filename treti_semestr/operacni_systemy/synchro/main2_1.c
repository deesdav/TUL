/* TASK2.1: zůstatek chráněný atomickou operací */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define OPERATIONS 1000
#define AMOUNT 100

atomic_t balance = ATOMIC_INIT(0);

void change_balance(long amount)
{
	/* čtení + přičtení + zápis jedním nepřerušitelným krokem */
	atomic_add(&balance, amount);
	k_yield();       /* přepnutí vláken už nic nerozbije */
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
	printf("Balance: %ld CZK (expected 0 CZK)\n", (long)atomic_get(&balance));
	return 0;
}
