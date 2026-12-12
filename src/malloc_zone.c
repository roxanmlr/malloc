#include "malloc_internal.h"

static struct map_arena *new_zone(size_t elmt_siz);

void *malloc_zone(size_t size, struct map_arena **zone, size_t max)
{
	if (!*zone && !(*zone = new_zone(max)))
		return NULL;
	struct map_arena *arena = *zone;
	while (1) {
		union mem *slot = &(arena->mem);
		for (int i = 0; i < N_ZONES; i++) {
			if (slot->free_mem.head.is_used == FREE_MEM) {
				slot->free_mem.head.is_used = USED_MEM;
				slot->used_mem.head.size = size;
				return slot->used_mem.data;
			}
			slot = (union mem *)((char *)slot + max);
		}
		if (!arena->next && !(arena->next = new_zone(max)))
			return NULL;
		arena = arena->next;
	}
}

static struct map_arena *new_zone(size_t elmt_siz)
{
	struct map_arena *arena = new_arena(N_ZONES * elmt_siz);
	if (!arena)
		return NULL;
	ft_memset(&(arena->mem), FREE_MEM, N_ZONES * elmt_siz);
	return arena;
}
