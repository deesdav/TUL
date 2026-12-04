/* TASK5.2: pojídající filozofové.
 * FORK_ORDERING 0 = deadlock, 1 = opraveno (nejdřív vidlička s nižším číslem) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define PHILOSOPHERS 5
#define MEALS 3

#define FORK_ORDERING 0

struct k_mutex forks[PHILOSOPHERS];

void philosopher(void *p1, void *p2, void *p3)
{
	int id = POINTER_TO_INT(p1);
	int first = id;                          /* levá vidlička */
	int second = (id + 1) % PHILOSOPHERS;    /* pravá vidlička */

#if FORK_ORDERING
	if (first > second) {                    /* poslední filozof (id 4) to má obráceně */
		int tmp = first;
		first = second;
		second = tmp;
	}
#endif

	for (int meal = 1; meal <= MEALS; meal++) {
		k_mutex_lock(&forks[first], K_FOREVER);
		k_msleep(10);                    /* přemýšlí, než sáhne po druhé */
		k_mutex_lock(&forks[second], K_FOREVER);

		printf("%5lld ms  philosopher %d eats meal %d (forks %d and %d)\n",
		       k_uptime_get(), id, meal, first, second);
		k_msleep(10);

		k_mutex_unlock(&forks[second]);
		k_mutex_unlock(&forks[first]);
		k_msleep(10);                    /* přemýšlí */
	}
}

static struct k_thread threads[PHILOSOPHERS];
K_THREAD_STACK_ARRAY_DEFINE(stacks, PHILOSOPHERS, STACK_SIZE);

int main(void)
{
	for (int i = 0; i < PHILOSOPHERS; i++) {
		k_mutex_init(&forks[i]);
	}
	for (int i = 0; i < PHILOSOPHERS; i++) {
		k_thread_create(&threads[i], stacks[i], STACK_SIZE, philosopher,
				INT_TO_POINTER(i), NULL, NULL, PRIORITY, 0, K_NO_WAIT);
	}
	for (int i = 0; i < PHILOSOPHERS; i++) {
		if (k_thread_join(&threads[i], K_SECONDS(3)) != 0) {
			printf("Philosopher %d is still hungry - deadlock?\n", i);
			return 0;
		}
	}
	printf("All philosophers have eaten.\n");
	return 0;
}
