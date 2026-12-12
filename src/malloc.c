#include "malloc_internal.h"

struct global_arena glob_ar = { };

pthread_mutex_t malloc_sync = PTHREAD_MUTEX_INITIALIZER;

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
	void *ret = NULL;
	if (size <= TINY_MAX)
		ret =
		    malloc_zone(size, &(glob_ar.tiny_zone),
				max_sizeof(TINY_MAX));
	else if (size <= SMALL_MAX)
		ret =
		    malloc_zone(size, &(glob_ar.small_zone),
				max_sizeof(SMALL_MAX));
	else
		ret = malloc_large(size);
	pthread_mutex_unlock(&malloc_sync);
	return ret;
}

size_t max_sizeof(size_t max)
{
	size_t elmt_siz = max;
	if (elmt_siz % sizeof(union mem))
		elmt_siz =
		    (elmt_siz / sizeof(union mem) + 1) * sizeof(union mem);
	elmt_siz += sizeof(union mem);
	return elmt_siz;
}
