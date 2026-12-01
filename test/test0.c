#include <stdio.h>
#include <stdlib.h>

void show_alloc_mem();
int main(int argc, char **argv) {
  if (argc == 1) {
    fprintf(stderr, "Usage : %s num ...\n", argv[0]);
    return 1;
  }
  for (int i = 1; i < argc; i++) {
    void *a = malloc(atoi(argv[i]));
    if (!a) {
      fprintf(stderr, "malloc of %d = nil\n", atoi(argv[i]));
      continue;
    }
    for (int j = 0; j < i; j++)
      ((char *)a)[j] = 0xCE;
  }
  show_alloc_mem();
}
