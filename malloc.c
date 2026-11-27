#include "malloc.h"
#include "malloc_internal.h"
#include <stdio.h>
// #define fprintf(...)
//  ========================== LIBFT_HELPER ====================

void *ft_memset(void *s, int c, size_t n) {
  char b;
  size_t i;

  b = (char)c;
  i = 0;
  while (i < n) {
    ((char *)s)[i] = b;
    i++;
  }
  return (s);
}

void *ft_memmove(void *dest, const void *src, size_t n) {
  size_t i;

  if (n == 0 || (dest == NULL && src == NULL))
    return (dest);
  if (dest <= src) {
    i = 0;
    while (i < n) {
      ((char *)dest)[i] = ((char *)src)[i];
      i++;
    }
  } else {
    i = n - 1;
    while (1) {
      ((char *)dest)[i] = ((char *)src)[i];
      if (i == 0)
        break;
      i--;
    }
  }
  return (dest);
}
// ========================== LIBFT_HELPER ====================

static arena_t global_arena = {};

//============================ MALLOC START=============================

static size_t calc_zone_siz(size_t z_siz, size_t n_zone, size_t page_siz) {
  z_siz = (z_siz / DEFAULT_ALIGN + !!(z_siz % DEFAULT_ALIGN)) * DEFAULT_ALIGN;
  z_siz = sizeof(zone_t) + z_siz * n_zone;
  z_siz = (z_siz / page_siz + !!(z_siz % page_siz)) * page_siz;
  return z_siz;
}

static zone_t *zone_new(enum e_zone_type ztyp) {
  size_t max, n_elem;
  switch (ztyp) {
  case TINY:
    max = TINY_MAX;
    n_elem = N_TINY;
    break;
  case SMALL:
    max = SMALL_MAX;
    n_elem = N_SMALL;
    break;
  default:
    return NULL;
  }
  size_t siz =
      calc_zone_siz(sizeof(small_t) + max, n_elem, global_arena.page_size);
  zone_t *zone = mmap(NULL, siz, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (zone == MAP_FAILED)
    return NULL;
  ft_memset(zone, 0, sizeof(zone));
  zone->ztyp = ztyp;
  zone->cap = (ptrdiff_t)(zone) + siz;
  zone->len = (ptrdiff_t)(zone) + sizeof(zone_t);
  return zone;
}

static int init_global_arena() {
  if (global_arena.page_size)
    return 1;
  global_arena.page_size = sysconf(_SC_PAGE_SIZE);
  global_arena.tiny = zone_new(TINY);
  if (!global_arena.tiny) {
    global_arena.page_size = 0;
    return 0;
  }
  global_arena.small = zone_new(SMALL);
  if (!global_arena.small) {
    munmap(global_arena.tiny,
           global_arena.tiny->cap - (ptrdiff_t)global_arena.tiny);
    global_arena.page_size = 0;
    return 0;
  }
  return 1;
}

static void *allocate_tiny_small(const size_t siz, zone_t **p_zone) {
  if (!p_zone && !*p_zone)
    return NULL;
  zone_t *zone = *p_zone;
  while (1) {
    ptrdiff_t ret = zone->len + sizeof(small_t);
    if (ret % DEFAULT_ALIGN)
      ret = (ret / DEFAULT_ALIGN + 1) * DEFAULT_ALIGN;
    if (ret + (ptrdiff_t)siz < zone->cap) {
      zone->len = ret + (ptrdiff_t)siz;
      small_t i = {.is_used = 1, .siz = (byte_t)siz};
      ft_memmove((void *)(ret - sizeof(i)), &i, sizeof(i));
      return (void *)ret;
    }
    if (!zone->next) {
      fprintf(stderr, "New pages\n");
      zone->next = zone_new(zone->ztyp);
      if (!zone->next)
        return NULL;
    }
    zone = zone->next;
  }
  return NULL;
}

static large_t *large_new(size_t siz) {
  size_t s =
      (sizeof(large_t) / DEFAULT_ALIGN + !!(sizeof(large_t) % DEFAULT_ALIGN)) *
          DEFAULT_ALIGN +
      siz;
  large_t *large =
      mmap(NULL, s, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (large == MAP_FAILED)
    return NULL;
  ft_memset(large, 0, sizeof(large_t));
  large->is_used = 1;
  large->siz = siz;
  return large;
}

static void *allocate_large(size_t siz) {
  size_t al =
      (sizeof(large_t) / DEFAULT_ALIGN + !!(sizeof(large_t) % DEFAULT_ALIGN));
  if (!global_arena.large) {
    global_arena.large = large_new(siz);
    return global_arena.large + al;
  }
  large_t *new = large_new(siz);
  if (!new)
    return NULL;
  large_t *cur = global_arena.large;
  while (cur->next)
    cur = cur->next;
  cur->next = new;
  return new + al;
}

void *malloc(size_t siz) {
  if (!init_global_arena())
    return NULL;
  if (siz <= TINY_MAX)
    return allocate_tiny_small(siz, &global_arena.tiny);
  if (siz <= SMALL_MAX)
    return allocate_tiny_small(siz, &global_arena.small);
  return allocate_large(siz);
}

//============================ MALLOC END===============================

//============================ FREE START===================================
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
//============================ FREE END=================================

//============================ REALLOC START============================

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

//============================ REALLOC END=============================
