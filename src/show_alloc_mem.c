#include "malloc_internal.h"

static size_t show_large_mem();

void show_alloc_mem()
{
	pthread_mutex_lock(&malloc_sync);
	size_t total_size = 0;
	ft_printf("TINY : %p\n", glob_ar.tiny_zone);
	ft_printf("SMALL : %p\n", glob_ar.small_zone);
	ft_printf("LARGE : %p\n", glob_ar.large_zone);
	total_size += show_large_mem();
	ft_printf("Total : %ld bytes\n", total_size);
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
			ft_printf("%p - %p : %ld bytes\n", d, d + s, s);
		}
		cur = cur->next;
	}
	return total_size;
}
