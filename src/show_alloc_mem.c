#include "malloc_internal.h"
#include <stdio.h>

extern arena_t global_arena;

static size_t show_zone(zone_t *zone) {
  size_t siz = 0;
  if (!zone->first)
    return siz;
  small_t p = {};
  ptrdiff_t cur = zone->first;
  while (cur) {
    ft_memmove(&p, (void *)cur, sizeof(small_t));
    if (p.is_used) {
      fprintf(stderr, "%p\t-\t%p : %ld bytes\n",
              (void *)(cur + sizeof(small_t)),
              (void *)(cur + p.siz + sizeof(small_t)), p.siz);
    }
    cur = p.next;
    siz += p.siz;
  }
  return siz;
}

void show_alloc_mem() {
  size_t total_siz = 0;
  {
    fprintf(stderr, "TINY\t: %p\n", global_arena.tiny);
    zone_t *cur = global_arena.tiny;
    while (cur) {
      total_siz += show_zone(cur);
      cur = cur->next;
    }
  }
  {
    fprintf(stderr, "SMALL\t: %p\n", global_arena.small);
    zone_t *cur = global_arena.small;
    while (cur) {
      total_siz += show_zone(cur);
      cur = cur->next;
    }
  }
  {
    fprintf(stderr, "LARGE\t: %p\n", global_arena.large);
    large_t *cur = global_arena.large;
    while (cur) {
      if (cur->is_used) {
        fprintf(stderr, "%p\t-\t%p : %ld bytes\n",
                (void *)(cur + sizeof(large_t)),
                (void *)(cur + cur->siz + sizeof(large_t)), cur->siz);
      }
      cur = cur->next;
    }
  }
  fprintf(stderr, "Total: %ld bytes\n", total_siz);
}
