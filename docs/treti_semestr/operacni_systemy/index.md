# Operační systémy

## Synchro

### main1_1.c

```c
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

```

### main1_2.c

```c
/* TASK1.2: skrytá chyba - stejný program, ale SIMULATE_INTERRUPT 0 */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define OPERATIONS 1000
#define AMOUNT 100

/* 1 = k_yield() uprostřed kritické sekce (chyba se projeví vždy)
 * 0 = bez k_yield() (chyba je skrytá, ale pořád tam je) - TASK1.2 */
#define SIMULATE_INTERRUPT 0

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

```

### main2_1.c

```c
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

```

### main2_2.c

```c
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

```

### main2_3.c

```c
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

```

### main3_1.c

```c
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

```

### main3_2.c

```c
/* TASK3.2: semafor jako signál "peníze dorazily" */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY 5
#define PAYMENTS 3
#define AMOUNT 1000

atomic_t balance = ATOMIC_INIT(0);
K_SEM_DEFINE(money_sent, 0, PAYMENTS);   /* začíná na 0 -> dcera musí čekat */

void mother(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < PAYMENTS; i++) {
		k_msleep(2000);
		atomic_add(&balance, AMOUNT);
		printf("%6lld ms  mother: sent %d CZK\n", k_uptime_get(), AMOUNT);
		k_sem_give(&money_sent);         /* signál dceři */
	}
}

void daughter(void *p1, void *p2, void *p3)
{
	for (int i = 0; i < PAYMENTS; i++) {
		printf("%6lld ms  daughter: waiting for money (sleeping)\n", k_uptime_get());
		k_sem_take(&money_sent, K_FOREVER);
		atomic_sub(&balance, AMOUNT);
		printf("%6lld ms  daughter: withdrew %d CZK, balance %ld CZK\n",
		       k_uptime_get(), AMOUNT, (long)atomic_get(&balance));
	}
}

K_THREAD_DEFINE(mother_tid, STACK_SIZE, mother, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(daughter_tid, STACK_SIZE, daughter, NULL, NULL, NULL, PRIORITY, 0, 0);

int main(void)
{
	k_thread_join(mother_tid, K_FOREVER);
	k_thread_join(daughter_tid, K_FOREVER);
	printf("Done.\n");
	return 0;
}

```

### main3_3.c

```c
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

```

### main4_1.c

```c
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

```

### main4_2.c

```c
/* TASK4.2: dedeni priority - ucet chranen MUTEXEM (USE_MUTEX 1) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define STACK_SIZE 1024

/* nižší číslo = vyšší priorita */
#define PAYMENT_PRIORITY 1
#define BACKUP_PRIORITY 2
#define STATEMENT_PRIORITY 3

#define USE_MUTEX 1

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

```

### main5_1.c

```c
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

```

### main5_2.c

```c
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

```

### main6_1.c

```c
/* TASK6.1: ztracene platby - bez ochrany (PROTECTION 0) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define WITHDRAWALS 100
#define AMOUNT 100

#define PROTECTION 0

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

```

### main6_2.c

```c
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

```

### main6_3.c

```c
/* TASK6.3: spinlock (PROTECTION 1) */
#include <stdio.h>
#include <zephyr/kernel.h>

#define WITHDRAWALS 100
#define AMOUNT 100

#define PROTECTION 1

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

```
