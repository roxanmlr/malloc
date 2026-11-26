#include "malloc.h"
#include "malloc_internal.h"
#include <stdio.h>
// #define fprintf(...)

static arena_t global_arena = {};

//============================ MALLOC START=============================

static int is_global_arena_init() { return 0; }

static int init_global_arena() {
  (void)global_arena;
  return 0;
}

static void *allocate_tiny(size_t siz) {
  (void)siz;
  return NULL;
}

static void *allocate_small(size_t siz) {
  (void)siz;
  return NULL;
}

static void *allocate_large(size_t siz) {
  (void)siz;
  return NULL;
}

void *malloc(size_t siz) {
  if (!is_global_arena_init()) {
    if (!init_global_arena())
      return NULL;
  }
  if (siz < TINY_MAX)
    return allocate_tiny(siz);
  if (siz < SMALL_MAX)
    return allocate_small(siz);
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

static void *ft_memmove(void *dest, void *src, size_t siz) {
  (void)src;
  (void)siz;
  return dest;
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
