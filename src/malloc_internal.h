#ifndef MALLOC_INTERNAL_H
#define MALLOC_INTERNAL_H
#include <pthread.h>
#include <sys/mman.h>
#include <stddef.h>
#include <unistd.h>
#include "malloc.h"
#ifndef STDERR_FILE_NO
#define STDERR_FILE_NO 2
#endif
#define P (PROT_READ | PROT_WRITE)
#define M (MAP_ANONYMOUS | MAP_PRIVATE)
#define USED_MEM 1
#define FREE_MEM 0

#ifndef TINY_MAX
#define TINY_MAX 256
#endif
#ifndef SMALL_MAX
#define SMALL_MAX 1024
#endif
#if TINY_MAX >= SMALL_MAX
#error "TINY_MAX must be less than SMALL_MAX"
#endif
#define N_ZONES 100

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
int ft_printf_fd(int fd, const char *format, ...);

/* Malloc helpers */
size_t max_sizeof(size_t max);
void *malloc_large(size_t size);
struct map_arena *new_arena(size_t size);
void *malloc_zone(size_t size, struct map_arena **zone, size_t max);

#endif
