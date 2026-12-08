#include <unistd.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

int main(void){
	void *p = malloc(27);
	fprintf(stderr, "p:%p\n", p);
	fprintf(stderr, "p%16 = %d\n", (ptrdiff_t) p%16);
	((char *)p)[26] = 0;
	for (int i = 0; i < 26; i++)
		((char *)p)[i] = 'A' + i;
	fprintf(stderr, "alphabet:%s\n", (char *)p);
	fprintf(stderr, "pid = %ld\n", getpid());
	sleep(10);
}
