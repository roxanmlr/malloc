#include "malloc_internal.h"

static size_t show_large_mem();
static size_t show_zone_mem(struct map_arena *arena, size_t elmt_siz);

void show_alloc_mem()
{
	pthread_mutex_lock(&malloc_sync);
	size_t total_size = 0;
	ft_printf_fd(STDERR_FILE_NO, "TINY : %p\n", glob_ar.tiny_zone);
	total_size += show_zone_mem(glob_ar.tiny_zone, max_sizeof(TINY_MAX));
	ft_printf_fd(STDERR_FILE_NO, "SMALL : %p\n", glob_ar.small_zone);
	total_size += show_zone_mem(glob_ar.small_zone, max_sizeof(SMALL_MAX));
	ft_printf_fd(STDERR_FILE_NO, "LARGE : %p\n", glob_ar.large_zone);
	total_size += show_large_mem();
	ft_printf_fd(STDERR_FILE_NO, "Total : %ld bytes\n", total_size);
	pthread_mutex_unlock(&malloc_sync);
}

static size_t show_large_mem()
{
	size_t total_size = 0;
	struct map_arena *cur = glob_ar.large_zone;
	while (cur) {
		if (cur->mem.used_mem.head.is_used == USED_MEM) {
			char *d = (char *)(cur->mem.used_mem.data);
			size_t s = cur->mem.used_mem.head.size;
			total_size += s;
			ft_printf_fd(STDERR_FILE_NO, "%p - %p : %ld bytes\n", d,
				     d + s, s);
		}
		cur = cur->next;
	}
	return total_size;
}

static size_t show_zone_mem(struct map_arena *arena, size_t elmt_siz)
{
	if (!arena)
		return 0;
	size_t siz = 0;
	while (1) {
		union mem *slot = &(arena->mem);
		for (int i = 0; i < N_ZONES; i++) {
			if (slot->free_mem.head.is_used != FREE_MEM) {
				char *d = (char *)(slot->used_mem.data);
				size_t s = slot->used_mem.head.size;
				siz += s;
				ft_printf_fd(STDERR_FILE_NO,
					     "%p - %p : %ld bytes\n", d, d + s,
					     s);
			}
			slot = (union mem *)((char *)slot + elmt_siz);
		}
		if (!arena->next)
			break;
		arena = arena->next;
	}
	return siz;
}
