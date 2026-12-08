#include "malloc_internal.h"

struct global_arena glob_ar = { };

static void *malloc_large(size_t size);
void *malloc(size_t size)
{
	if (!glob_ar.page_size) {
		if ((glob_ar.page_size = sysconf(_SC_PAGESIZE)) == -1) {
			glob_ar.page_size = 0;
			return NULL;
		}
	}
	return malloc_large(size);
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
	arena->mem.used_mem.size = size;
	return arena;
}

static void *malloc_large(size_t size)
{
	if (!glob_ar.large_zone) {
		struct map_arena *arena = new_arena(size);
		if (!arena)
			return NULL;
		glob_ar.large_zone = arena;
		return arena->mem.used_mem.data;
	}
	struct map_arena *cur = glob_ar.large_zone;
	while (!cur->next)
		cur = cur->next;
	cur->next = new_arena(size);
	if (!cur->next)
		return NULL;
	return (cur->next)->mem.used_mem.data;
}
