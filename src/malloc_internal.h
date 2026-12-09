#ifndef MALLOC_INTERNAL_H
#define MALLOC_INTERNAL_H
#include <unistd.h>
#include <sys/mman.h>
#include "malloc.h"
#define P (PROT_READ | PROT_WRITE)
#define M (MAP_ANONYMOUS | MAP_PRIVATE)

struct head_mem {
	size_t size;
	size_t _unused;
};

struct free_mem {
	struct head_mem head;
	struct free_mem *pred;
	struct free_mem *next;
};

struct used_mem {
	struct head_mem head;
	unsigned char data[];
};

union mem {
	struct free_mem free_mem;
	struct used_mem used_mem;
};

struct map_arena {
	struct map_arena *next;
	size_t cap;
	union mem mem;
};

struct global_arena {
	long page_size;
	struct map_arena *large_zone;
};

extern struct global_arena glob_ar;

void *ft_memset(void *s, int c, size_t n);
#endif
