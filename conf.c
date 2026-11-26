#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>

int main() {
  fprintf(stderr, "PAGE_SIZE = %ld\n", sysconf(_SC_PAGE_SIZE));
  struct rlimit rlim = {};
  if (getrlimit(RLIMIT_AS, &rlim)) {
    perror("getrlimit");
    return 1;
  }
  fprintf(stderr, "rlmit_cur = %ld;\nrmilit_hard= %ld\n", rlim.rlim_cur,
          rlim.rlim_max);
}
