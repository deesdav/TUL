/* TASK1.2: stejné adresy pokaždé - stejný program, ale build pro qemu_cortex_r5 */
#include <stdio.h>
#include <zephyr/kernel.h>

int initialized = 42;               /* globální s hodnotou -> .data (RAM) */
int zeroed;                         /* globální bez hodnoty -> .bss (RAM) */
const char greeting[] = "Hello";    /* konstanta -> flash */

int main(void)
{
	int local = 1;                  /* lokální proměnná -> zásobník vlákna */
	static int counter;             /* statická lokální -> .bss, ne zásobník */

	printf("code   (main):        %p\n", (void *)main);
	printf("const  (greeting):    %p\n", (void *)greeting);
	printf("data   (initialized): %p\n", (void *)&initialized);
	printf("bss    (zeroed):      %p\n", (void *)&zeroed);
	printf("static (counter):     %p\n", (void *)&counter);
	printf("stack  (local):       %p\n", (void *)&local);
	return 0;
}
