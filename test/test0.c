#include <stdlib.h>
#include <stdio.h>
#include "malloc_internal.h"

void alloc_free_one_zone(size_t max, size_t min)
{
	void *slot[N_ZONES] = { };
	for (int i = 0; i < N_ZONES; i++) {
		int siz = rand() % (max - min + 1) + min;
		slot[i] = malloc(siz);
		//fprintf(stderr, "allocated %d\n", i);
	}
	show_alloc_mem();
	for (int i = 0; i < N_ZONES; i++)
		free(slot[i]);
	show_alloc_mem();
}

void alloc_tiny()
{
	fprintf(stderr, "MSG First alloc\n");
	alloc_free_one_zone(TINY_MAX, 0);
	fprintf(stderr, "MSG Second alloc\n");
	alloc_free_one_zone(TINY_MAX, 0);
	fprintf(stderr, "MSG End alloc\n");
}

void alloc_small()
{
	fprintf(stderr, "MSG First alloc\n");
	alloc_free_one_zone(SMALL_MAX, TINY_MAX + 1);
	fprintf(stderr, "MSG Second alloc\n");
	alloc_free_one_zone(SMALL_MAX, TINY_MAX + 1);
	fprintf(stderr, "MSG End alloc\n");
}

void alloc_large()
{
	fprintf(stderr, "MSG First alloc\n");
	alloc_free_one_zone(100000, SMALL_MAX + 1);
	fprintf(stderr, "MSG Second alloc\n");
	alloc_free_one_zone(100000, SMALL_MAX + 1);
	fprintf(stderr, "MSG End alloc\n");
}

int main(void)
{
	fprintf(stderr, "MSG START MAIN\n");
	srand(time(NULL));
	fprintf(stderr, "MSG START ALLOC TINY\n");
	alloc_tiny();
	fprintf(stderr, "MSG END ALLOC TINY\n");
	fprintf(stderr, "MSG START ALLOC SMALL\n");
	alloc_small();
	fprintf(stderr, "MSG END ALLOC SMALL\n");
	fprintf(stderr, "MSG START ALLOC LARGE\n");
	alloc_large();
	fprintf(stderr, "MSG END ALLOC LARGE\n");
}
