#include <stdio.h>
#include <stdlib.h>

void show_alloc_mem();
int main(int argc, char **argv) {
  if (argc == 1) {
    fprintf(stderr, "Usage : %s num ...\n", argv[0]);
    return 1;
  }
  int max = atoi(argv[1]);
  void *tab[max] = {};
  fprintf(stderr, "Creates a tab of %d pointers\n", max);
  int n = 0;
  for (int i = 2; i < argc; i++) {
    if (argv[i][0] == 'f') {
      int p = atoi(argv[i] + 1);
      fprintf(stderr, "Freeing %p\n", tab[p]);
      free(tab[p]);
      continue;
    }
    if (argv[i][0] == 's') {
      show_alloc_mem();
      continue;
    }
    void *a = malloc(atoi(argv[i]));
    if (!a) {
      fprintf(stderr, "malloc of %d = nil\n", atoi(argv[i]));
      continue;
    }
    tab[n] = a;
    n++;
    for (int j = 0; j < i; j++)
      ((char *)a)[j] = 0xCE;
  }
  show_alloc_mem();
}
