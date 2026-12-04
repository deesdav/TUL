#include <stdio.h>
#include <zephyr/kernel.h>

int init_num = 42;
int zero_num;
const char hello_text[] = "Hello";

int main(void)
{
	int x = 1;
	static int count;

	printf("code   (main):        %p\n", (void *)main);
	printf("const  (hello_text):  %p\n", (void *)hello_text);
	printf("data   (init_num):    %p\n", (void *)&init_num);
	printf("bss    (zero_num):    %p\n", (void *)&zero_num);
	printf("static (count):       %p\n", (void *)&count);
	printf("stack  (x):           %p\n", (void *)&x);
	return 0;
}
