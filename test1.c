#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  // int t[] = {0, 1, 7, 7, 7, 7, 7, 13, 17, 19, 29, 77, 12, 78, 126};
  int t[] = {7, 15, 22, 0};
  for (long unsigned int i = 0; i < sizeof(t) / sizeof(t[0]); i++) {
    void *a = malloc(t[i]);
    int tab[] = {128, 64, 32, 16, 8, 4, 2};
    int last = 0;
    for (long unsigned int j = 0; j < sizeof(tab) / sizeof(tab[0]); j++) {
      if (((ptrdiff_t)a % tab[j]) == 0) {
        last = tab[j];
        break;
      }
    }
    if (last)
      fprintf(stderr, "%p - %d : multiple %d\n", a, t[i], last);
    last = 0;
  }
}
