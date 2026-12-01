ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME			= libft_malloc.so
NAME_HOST		= libft_malloc_$(HOSTTYPE).so
CC			= cc
CFLAGS			= -Wall -Wextra -Werror -g
LDFLAGS			= -shared -g
LIBFT_HELPER		= libft/ft_memset.c libft/ft_memmove.c libft/ft_putstr_fd.c libft/ft_putnbr_fd.c libft/ft_putchar_fd.c libft/ft_strlen.c libft/ft_puthex_fd.c
MALLOC_SOURCES		= malloc.c realloc.c free.c show_alloc_mem.c $(LIBFT_HELPER)
MALLOC_HEADERS		= malloc.h
MALLOC_OBJECTS		= $(patsubst %.c,%.o,$(MALLOC_SOURCES))

all: $(NAME)

$(NAME): $(NAME_HOST)
	ln -sfv $(NAME_HOST) $(NAME)

$(NAME_HOST): $(MALLOC_OBJECTS)
	$(CC) $(LDFLAGS)  $^ -o $@

$(MALLOC_OBJECTS):%.o : %.c
	$(CC) $(CFLAGS) -fpic -c $^ -o $@
clean:
	rm -f $(MALLOC_OBJECTS)
fclean: clean
	rm -rf $(NAME) $(NAME_HOST)
re: fclean all

.PHONY: all clean fclean re ffclean
# ____________ Test
TEST_LDFLAGS = -Wall -Wextra -Werror -Wno-error=free-nonheap-object -g
TEST_CFLAGS = -Wall -Wextra -Werror  -g

play: play0 play1 play2
play0: test0
test0: test0.c | libft_malloc.so
	$(CC) -g  $^ -L. -lft_malloc -Wl,-rpath,'$$ORIGIN' -o test0
mult: test0
	./test0 2>&1 | cut -d ' ' -f 8 | sort | uniq
play1: test1 $(NAME)
	LD_LIBRARY_PATH=. LD_PRELOAD=libft_malloc.so ./test1
play2: test2
	./test2
test1: test1.c
	$(CC) $(TEST_LDFLAGS) $^ -o $@
test2: test2.c
	$(CC) $(TEST_LDFLAGS) $^ -o $@ -ldl
test_clean:
	rm -f test*.o
test_fclean: test_clean
	rm -f test{0..10}
test_re: test_fclean play

ffclean: fclean test_fclean
	rm -rf libft_malloc*.so
.PHONY: play test_clean test_fclean test_re f

f:
	find . -type f \( -name "*.c" -o -name "*.h" \) -not -path './libft/*' -not -path './.git/*' -exec clang-format -i {} +

