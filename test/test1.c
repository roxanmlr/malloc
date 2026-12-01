#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
void show_alloc_mem();

int main(void) {
  // int t[] = {0, 1, 7, 7, 7, 7, 7, 13, 17, 19, 29, 77, 12, 78, 126};
  // int t[] = {7, 15, 22, 0, 6, 12, 36};
  int t[8096] = {};
  int i = 0;
  for (; i < sizeof(t) / sizeof(t[0]) && i < 120; ++i)
    t[i] = 64;
  for (; i < sizeof(t) / sizeof(t[0]) && i < 240; ++i)
    t[i] = 256;
  for (; i < sizeof(t) / sizeof(t[0]); ++i)
    t[i] = 16;
  for (long unsigned int i = 0; i < sizeof(t) / sizeof(t[0]); i++) {
    void *a = malloc(t[i]);
    // fprintf(stderr, "%d -- %p - %d\n", i, a, t[i]);
    for (int j = 0; j < t[i]; j++) {
      ((char *)a)[j] = 15;
    } //*/
    int tab[] = {128, 64, 32, 16, 8, 4, 2};
    int last = 0;
    for (long unsigned int j = 0; j < sizeof(tab) / sizeof(tab[0]); j++) {
      if (((ptrdiff_t)a % tab[j]) == 0) {
        last = tab[j];
        break;
      }
    }
    //    fprintf(stderr, "%d -- %p - %d : multiple %d\n", i, a, t[i], last);
    last = 0;
  }
  show_alloc_mem();
}
