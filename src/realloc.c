#include "malloc_internal.h"

static int no_alloc_need(struct map_arena *arena, size_t size);
void *realloc(void *p, size_t size)
{
	if (!p)
		return malloc(size);
	pthread_mutex_lock(&malloc_sync);
	struct map_arena *arena =
	    (struct map_arena *)((char *)p -
				 offsetof(struct map_arena, mem.used_mem.data));
	if (arena->mem.used_mem.head.is_used == FREE_MEM) {
		pthread_mutex_unlock(&malloc_sync);
		return NULL;
	}
	if (no_alloc_need(arena, size)) {
		arena->mem.used_mem.head.size = size;
		pthread_mutex_unlock(&malloc_sync);
		return p;
	}
	pthread_mutex_unlock(&malloc_sync);
	void *ret = malloc(size);
	if (!ret)
		return NULL;
	pthread_mutex_lock(&malloc_sync);
	if (arena->mem.used_mem.head.is_used == FREE_MEM) {
		pthread_mutex_unlock(&malloc_sync);
		free(ret);
		return NULL;
	}
	size_t min_size = arena->mem.used_mem.head.size;
	if (min_size > size)
		min_size = size;
	ft_memmove(ret, p, min_size);
	pthread_mutex_unlock(&malloc_sync);
	free(p);
	return ret;
}

static int no_alloc_need(struct map_arena *arena, size_t size)
{
	size_t new_cap = sizeof(struct map_arena) + size;
	if (new_cap % glob_ar.page_size)
		new_cap = (new_cap / glob_ar.page_size + 1) * glob_ar.page_size;
	return (new_cap <= arena->cap);
}
