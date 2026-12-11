#ifndef MALLOC_INTERNAL_H
#define MALLOC_INTERNAL_H
#include <pthread.h>
#include <sys/mman.h>
#include <stddef.h>
#include <unistd.h>
#include "malloc.h"
#define P (PROT_READ | PROT_WRITE)
#define M (MAP_ANONYMOUS | MAP_PRIVATE)
#define USED_MEM 1
#define FREE_MEM 0

struct head_mem {
	size_t size;
	size_t is_used;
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
	struct map_arena *tiny_zone;
	struct map_arena *small_zone;
	struct map_arena *large_zone;
	struct map_arena *large_first_free;
};

extern struct global_arena glob_ar;
extern pthread_mutex_t malloc_sync;

void *ft_memset(void *s, int c, size_t n);
void *ft_memmove(void *dest, void *src, size_t n);
int ft_printf(const char *format, ...);

/* Malloc helpers */
void *malloc_large(size_t size);
struct map_arena *new_arena(size_t size);
#endif
