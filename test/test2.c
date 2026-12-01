#include <dlfcn.h>
#include <stdio.h>

int main() {
  void *handle;

  if (!(handle = dlopen("./libft_malloc.so", RTLD_LAZY))) {
    fprintf(stderr, "Erreur de chargement de la bibliotheque : %s\n",
            dlerror());
    return 1;
  }

  typedef void (*show_mem_func)();
  show_mem_func show_alloc_mem;
  if (!(show_alloc_mem = (show_mem_func)dlsym(handle, "show_alloc_mem"))) {
    fprintf(stderr, "Erreur fonction non trouvée: %s\n", dlerror());
    return 1;
  }

  show_alloc_mem();

  dlclose(handle);
  return 0;
}
