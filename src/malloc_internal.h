#ifndef MALLOC_INTERNAL_H
#define MALLOC_INTERNAL_H
#include "libft/libft.h"
#include "malloc.h"
#include <stdio.h>
// #define fprintf(...)
#include <sys/mman.h>
#include <sys/resource.h>
#include <unistd.h>

#define N_ZONE 100
#define DEFAULT_ALIGN 16

#ifndef N_TINY
#define N_TINY 128
#endif
#if N_TINY < N_ZONE
#error "N_TINY must be superior or equal to " N_ZONE
#endif

#define TINY_MAX 64
#define SMALL_MAX 256

#ifndef N_SMALL
#define N_SMALL 128
#endif
#if N_SMALL < N_ZONE
#error "N_SMALL must be superior or equal to " N_ZONE
#endif
#ifndef N_LARGES_BY_BLOCK
#define N_LARGES_BY_BLOCK 128
#endif
#if N_LARGES_BY_BLOCK < N_ZONE
#error "N_LARGES_BY_BLOCK must be superior or equal to " N_ZONE
#endif

/*
 *
 */

typedef unsigned char byte_t;
typedef enum e_zone_type { INVALID, TINY, SMALL, LARGE } zone_type_t;

/*
 * struct zone_s is a header placed on top of the mmap
 * cap is ptr to the end of zone
 * len is ptr to the start of the non used zone
 */
typedef struct zone_s {
  zone_type_t ztyp;
  struct zone_s *next;
  ptrdiff_t first;
  ptrdiff_t cap;
  ptrdiff_t len;
} zone_t;

/*
 * large_t is a header placed on top of each large allocation
 */
typedef struct large_s {
  struct large_s *next;
  byte_t is_used;
  size_t siz;
} large_t;
/*
 * global struct used to manage all allocations
 */
typedef struct arena_s {
  size_t page_size;
  zone_t *tiny;
  zone_t *small;
  large_t *large;
} arena_t;

/*
 * small_t is a header placed on top of each tiny and small allocation
 */
typedef struct small_s {
  ptrdiff_t next;
  byte_t is_used;
  size_t siz;
} small_t;

extern arena_t global_arena;
#endif
