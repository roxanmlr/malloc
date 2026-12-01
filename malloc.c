#include "malloc_internal.h"

arena_t global_arena = {};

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
      small_t head_data = {.is_used = 1, .siz = siz};
      ptrdiff_t head = ret - sizeof(small_t);
      ft_memmove((void *)head, &head_data, sizeof(small_t));
      if (!zone->first)
        zone->first = head;
      else {
        ptrdiff_t cur = zone->first;
        while (cur < zone->len) {
          ptrdiff_t b = cur;
          small_t p = {};
          ft_memmove(&p, (void *)cur, sizeof(small_t));
          /*je parcours jusqu'au dernier*/
          if (!p.next) /*dernier*/ {
            if (cur < head) { /*le dernier est avant head*/
              p.next = head;
              ft_memmove((void *)cur, &p, sizeof(small_t));
              break;
            } else if (cur > head) { /*le dernier est apres head*/
              small_t i = {};
              ft_memmove(&i, (void *)head, sizeof(small_t));
              i.next = cur;
              break;
            }
            /*TODO: head le dernier*/
            head_data.next = 0;
            ft_memmove((void *)head, &head_data, sizeof(small_t));
            break;
          }
          if (b >= p.next) /* pas de recul*/
            break;
          cur = p.next; /* avancer */
        }
      }
      return (void *)ret;
    }
    if (!zone->next) {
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
