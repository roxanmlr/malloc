#include "malloc_internal.h"

extern arena_t global_arena;

static int can_grow(void *ptr, size_t siz, zone_t **zone) {
  (void)ptr;
  (void)siz;
  (void)zone;
  return 0;
}

static void *auto_grow(void *ptr, size_t siz, zone_t *zone) {
  (void)siz;
  (void)zone;
  return ptr;
}

static size_t get_size(void *ptr, zone_t *zone) {
  (void)ptr;
  (void)zone;
  return 0;
}

void *realloc(void *ptr, size_t siz) {
  if (!ptr)
    return malloc(siz);
  zone_t *zone = NULL;
  if (can_grow(ptr, siz, &zone))
    return auto_grow(ptr, siz, zone);
  void *ret = malloc(siz);
  if (!ret) {
    free(ptr);
    return NULL;
  }
  ft_memmove(ret, ptr, get_size(ptr, zone));
  free(ptr);
  return ret;
}
