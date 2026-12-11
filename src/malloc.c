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
	void *ret = malloc_large(size);
	pthread_mutex_unlock(&malloc_sync);
	return ret;
}
