#include "malloc_internal.h"

void free(void *p)
{
	if (!p)
		return;
	pthread_mutex_lock(&malloc_sync);
	struct map_arena *arena =
	    (struct map_arena *)((char *)p -
				 offsetof(struct map_arena, mem.used_mem.data));
	arena->mem.used_mem.head.is_used = FREE_MEM;
	if (!glob_ar.large_first_free) {
		glob_ar.large_first_free = arena;
		arena->mem.free_mem.pred = NULL;
	} else {
		struct map_arena *cur = glob_ar.large_first_free;
		while (cur->mem.free_mem.next)
			cur = (struct map_arena *)cur->mem.free_mem.next;
		arena->mem.free_mem.pred = (struct free_mem *)cur;
		cur->mem.free_mem.next = (struct free_mem *)arena;
	}
	arena->mem.free_mem.next = NULL;
	pthread_mutex_unlock(&malloc_sync);
}
