/* TASK3.1: přepážky v bance - čítací semafor + zásobník volných přepážek */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define CUSTOMERS 8
#define COUNTERS 3
#define VISITS 2

/* zásobník čísel volných přepážek */
static int stack[COUNTERS];
static int top = -1;

static void push(int counter)
{
	if (top < COUNTERS - 1) {
		stack[++top] = counter;
	}
}

static int pop(void)
{
	return (top >= 0) ? stack[top--] : -1;
}

K_SEM_DEFINE(counters_sem, COUNTERS, COUNTERS);  /* kolik je volných přepážek */
K_MUTEX_DEFINE(stack_mutex);                     /* chrání zásobník */

void customer(void *p1, void *p2, void *p3)
{
	int id = POINTER_TO_INT(p1);

	for (int visit = 0; visit < VISITS; visit++) {
		printf("%6lld ms  customer %d waits\n", k_uptime_get(), id);
		k_sem_take(&counters_sem, K_FOREVER);

		k_mutex_lock(&stack_mutex, K_FOREVER);
		int counter = pop();
		k_mutex_unlock(&stack_mutex);

		printf("%6lld ms  customer %d is served at counter %d\n",
		       k_uptime_get(), id, counter);
		k_msleep(500);

		/* nejdřív vrátit číslo přepážky, až potom dát semafor */
		k_mutex_lock(&stack_mutex, K_FOREVER);
		push(counter);
		k_mutex_unlock(&stack_mutex);
		printf("%6lld ms  customer %d leaves counter %d\n",
		       k_uptime_get(), id, counter);
		k_sem_give(&counters_sem);

		k_msleep(1500);
	}
}

static struct k_thread threads[CUSTOMERS];
K_THREAD_STACK_ARRAY_DEFINE(stacks, CUSTOMERS, STACK_SIZE);

int main(void)
{
	for (int i = 1; i <= COUNTERS; i++) {
		push(i);
	}
	for (int i = 0; i < CUSTOMERS; i++) {
		k_thread_create(&threads[i], stacks[i], STACK_SIZE, customer,
				INT_TO_POINTER(i + 1), NULL, NULL,
				PRIORITY, 0, K_MSEC(i * 100));
	}
	for (int i = 0; i < CUSTOMERS; i++) {
		k_thread_join(&threads[i], K_FOREVER);
	}
	printf("The bank is closed.\n");
	return 0;
}
