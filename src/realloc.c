#include "malloc_internal.h"

static int no_alloc_need(struct map_arena *arena, size_t size);
void *realloc(void *p, size_t size)
{
	pthread_mutex_lock(&malloc_sync);
	struct map_arena *arena =
	    (struct map_arena *)((char *)p -
				 offsetof(struct map_arena, mem.used_mem.data));
	if (no_alloc_need(arena, size)) {
		arena->mem.used_mem.head.size = size;
		pthread_mutex_unlock(&malloc_sync);
		return p;
	}
	void *ret = malloc(size);
	if (ret) {
		ft_memmove(ret, p, arena->mem.used_mem.head.size);
		free(p);
	}
	pthread_mutex_unlock(&malloc_sync);
	return ret;
}

static int no_alloc_need(struct map_arena *arena, size_t size)
{
	size_t new_cap = sizeof(struct map_arena) + size;
	if (new_cap % glob_ar.page_size)
		new_cap = (new_cap / glob_ar.page_size + 1) * glob_ar.page_size;
	return (new_cap <= arena->cap);
}
