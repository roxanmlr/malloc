#include <unistd.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void show_alloc_mem();

void show_alphabet()
{
	void *p = malloc(27);
	fprintf(stderr, "p:%p\n", p);
	fprintf(stderr, "p%16 = %d\n", (ptrdiff_t)p % 16);
	((char *)p)[26] = 0;
	for (int i = 0; i < 26; i++)
		((char *)p)[i] = 'A' + i;
	fprintf(stderr, "alphabet:%s\n", (char *)p);
	show_alloc_mem();
	free(p);
	show_alloc_mem();
}

void alloc_big()
{
#define BIG 1000000
	int *p = malloc(sizeof(int) * BIG);
	fprintf(stderr, "p:%p\n", p);
	fprintf(stderr, "p%16 = %d\n", (ptrdiff_t)p % 16);
	for (int i = 0; i < BIG; i++)
		p[i] = i;
	for (int i = BIG - 10; i < BIG; i++)
		fprintf(stderr, "p[%d] = %d\n", i, p[i]);
	show_alloc_mem();
	free(p);
#undef BIG
}

void grow()
{
//      printf("==========Grow test=====\n");
	void *p = malloc(10);
	show_alloc_mem();
	p = realloc(p, 1024);
	show_alloc_mem();
	p = realloc(p, 8192);
	show_alloc_mem();
	free(p);
	show_alloc_mem();
//      printf("==========Grow test=====\n");
}

void multiple_malloc()
{
#define MAX 1000
	void *p[MAX];
	for (int i = 0; i < MAX; i++)
		p[i] = malloc(i + 100);
	show_alloc_mem();
	printf("Let's free\n");
	for (int i = 0; i < MAX; i++)
		free(p[i]);
	show_alloc_mem();
#undef MAX
}

int main(void)
{
	show_alphabet();
	//alloc_big();
	//multiple_malloc();
	//grow();
}
