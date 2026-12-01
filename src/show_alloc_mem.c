#include "malloc_internal.h"

extern arena_t global_arena;

static void puthex_fd(int64_t nb, int fd) {
  if (nb == 0x7FFFFFFFFFFFFFFF) {
    ft_putstr_fd("7FFFFFFFFFFFFFFF", fd);
    return;
  }
  if (nb < 0) {
    nb = -nb;
    write(fd, "-", 1);
  }
  if (nb > 0xF)
    puthex_fd(nb / 0x10, fd);
  char c = "0123456789ABCDEF"[nb % 0x10];
  write(fd, &c, 1);
}

static void show_one_alloc(ptrdiff_t start, size_t siz) {
  ft_putstr_fd("0x", 2);
  puthex_fd(start, 2);
  ft_putstr_fd("\t-\t0x", 2);
  puthex_fd(start + siz, 2);
  ft_putstr_fd(" : ", 2);
  ft_putnbr_fd(siz, 2);
  ft_putstr_fd(" bytes\n", 2);
}

static size_t show_zone(zone_t *zone) {
  size_t siz = 0;
  if (!zone->first)
    return siz;
  small_t p = {};
  ptrdiff_t cur = zone->first;
  while (cur) {
    ft_memmove(&p, (void *)cur, sizeof(small_t));
    if (p.is_used)
      show_one_alloc(cur + sizeof(small_t), p.siz);
    cur = p.next;
    siz += p.siz;
  }
  return siz;
}

static void show_start_zone(char *str, ptrdiff_t zone) {
  ft_putstr_fd(str, 2);
  puthex_fd(zone, 2);
  ft_putstr_fd("\n", 2);
}

void show_alloc_mem() {
  size_t total_siz = 0;
  {
    show_start_zone("TINY\t: 0x", (ptrdiff_t)global_arena.tiny);
    zone_t *cur = global_arena.tiny;
    while (cur) {
      total_siz += show_zone(cur);
      cur = cur->next;
    }
  }
  {
    show_start_zone("SMALL\t: 0x", (ptrdiff_t)global_arena.small);
    zone_t *cur = global_arena.small;
    while (cur) {
      total_siz += show_zone(cur);
      cur = cur->next;
    }
  }
  {
    show_start_zone("LARGE\t: 0x", (ptrdiff_t)global_arena.large);
    large_t *cur = global_arena.large;
    while (cur) {
      if (cur->is_used)
        show_one_alloc((ptrdiff_t)(cur + sizeof(large_t)), cur->siz);
      cur = cur->next;
    }
  }
  {
    ft_putstr_fd("Total: ", 2);
    ft_putnbr_fd(total_siz, 2);
    ft_putstr_fd(" bytes\n", 2);
  }
}
