#include "malloc_internal.h"

struct global_arena glob_ar = { };

pthread_mutex_t malloc_sync = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

static void *malloc_large(size_t size);
void *malloc(size_t size)
{
	pthread_mutex_lock(&malloc_sync);
	if (!glob_ar.page_size) {
		if ((glob_ar.page_size = sysconf(_SC_PAGESIZE)) == -1) {
			glob_ar.page_size = 0;
			pthread_mutex_unlock(&malloc_sync);
			return NULL;
		}
	}
	void *ret = malloc_large(size);
	pthread_mutex_unlock(&malloc_sync);
	return ret;
}

static struct map_arena *new_arena(size_t size);

static void *malloc_large(size_t size)
{
	struct map_arena *arena = new_arena(size);
	if (!arena)
		return NULL;
	if (!glob_ar.large_zone)
		glob_ar.large_zone = arena;
	else {
		struct map_arena *cur = glob_ar.large_zone;
		while (cur->next)
			cur = cur->next;
		cur->next = arena;
	}
	return arena->mem.used_mem.data;
}

static struct map_arena *new_arena(size_t size)
{
	size_t cap = sizeof(struct map_arena) + size;
	if (cap % glob_ar.page_size)
		cap = (cap / glob_ar.page_size + 1) * glob_ar.page_size;
	struct map_arena *arena = mmap(NULL, cap, P, M, -1, 0);
	if (arena == MAP_FAILED)
		return NULL;
	ft_memset(arena, 0, sizeof(struct map_arena));
	arena->cap = cap;
	arena->mem.used_mem.head.size = size;
	arena->mem.used_mem.head.is_used = USED_MEM;
	return arena;
}
