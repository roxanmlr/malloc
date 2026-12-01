#include "malloc_internal.h"

extern arena_t global_arena;

/*
 * check if a ptr was issued by our allocation
 */
static zone_t *could_be_allocated(void *ptr) {
  (void)ptr;
  return 0;
}

/*
 * free the ptr
 */
static void set_ptr_free(void *ptr, zone_t *zone) {
  (void)ptr;
  (void)zone;
}

static void resize_arena() {}

void free(void *ptr) {
  if (!ptr)
    return;
  zone_t *zone = NULL;
  if (!(zone = could_be_allocated(ptr)))
    *(volatile int *)0 = 0; /*Voluntarily segfault, could not free not allocated
                               or corrupted memory*/
  set_ptr_free(ptr, zone);
  resize_arena();
}
