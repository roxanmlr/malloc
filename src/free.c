#include "malloc_internal.h"

extern arena_t global_arena;

static void voluntarily_crash() {
  *(volatile int *)0 = 0; /*Voluntarily segfault, could not free not allocated
                             or corrupted memory*/
}

static int set_free_if_in_zone(ptrdiff_t p, zone_t *zone) {
  zone_t *cur = zone;
  ptrdiff_t al = (ptrdiff_t)((sizeof(large_t) / DEFAULT_ALIGN +
                              !!(sizeof(large_t) % DEFAULT_ALIGN)) *
                             DEFAULT_ALIGN);
  while (cur) {
    if (cur->first <= p && p < cur->cap) {
      ptrdiff_t c = cur->first;
      while (c < cur->len) {
        ptrdiff_t b = c;
        small_t k = {};
        ft_memmove(&k, (void *)(p - al), sizeof(small_t));
        if (c + al == p) {
          if (!k.is_used)
            voluntarily_crash();
          k.is_used = 0;
          return 1;
        }
        c = k.next;
        if (b > c)
          break;
      }
      return 0;
    }
    cur = cur->next;
  }
  return 0;
}
/*
 * check if a ptr was issued by our allocation
 */
static int set_free(void *ptr) {
  int ret = 0;
  ptrdiff_t p = (ptrdiff_t)ptr;
  if ((ret = set_free_if_in_zone(p, global_arena.tiny)))
    return ret;
  if ((ret = set_free_if_in_zone(p, global_arena.small)))
    return ret;
  return ret;
}

static void resize_arena() {}

void free(void *ptr) {
  if (!ptr)
    return;
  {
    size_t al = (sizeof(large_t) / DEFAULT_ALIGN +
                 !!(sizeof(large_t) % DEFAULT_ALIGN)) *
                DEFAULT_ALIGN;
    ptrdiff_t p = (ptrdiff_t)ptr;
    large_t *cur = global_arena.large;
    while (cur) {
      if (p == (ptrdiff_t)cur + (ptrdiff_t)al) {
        if (!cur->is_used)
          voluntarily_crash();
        cur->is_used = 0;
        return;
      }
      if ((ptrdiff_t)cur <= p &&
          p < (ptrdiff_t)cur + (ptrdiff_t)(al + cur->siz))
        voluntarily_crash();
      cur = cur->next;
    }
  }
  if (!set_free(ptr))
    voluntarily_crash();
  resize_arena();
}
