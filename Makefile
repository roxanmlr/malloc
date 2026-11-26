ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME			= libft_malloc.so
NAME_HOST		= libft_malloc_$(HOSTTYPE).so
CC			= cc
CFLAGS			= -Wall -Wextra -Werror -fpic -g
LDFLAGS			= -shared -g

MALLOC_SOURCES		= malloc.c
MALLOC_HEADERS		= malloc.h
MALLOC_OBJECTS		= $(patsubst %.c,%.o,$(MALLOC_SOURCES))

all: $(NAME)

$(NAME): $(NAME_HOST)
	ln -sfv $(NAME_HOST) $(NAME)

$(NAME_HOST): $(MALLOC_OBJECTS)
	$(CC) $(LDFLAGS)  $^ -o $@

%.o : %.c
	$(CC) $(CFLAGS) -c $^ -o $@
clean:
	rm -f $(MALLOC_OBJECTS)
fclean: clean
	rm -rf $(NAME) $(NAME_HOST)
re: fclean all

.PHONY: all clean fclean re ffclean
# ____________ Test
TEST_LDFLAGS = -Wall -Wextra -Werror -Wno-error=free-nonheap-object -g
TEST_CFLAGS = -Wall -Wextra -Werror  -g

play: play1 play2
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
	rm -f test{1..10}
test_re: test_fclean play

ffclean: fclean test_fclean
	rm -rf libft_malloc*.so
.PHONY: play test_clean test_fclean test_re f

f:
	find . -type f \( -name "*.c" -o -name "*.h" \) -not -path './libft/*' -not -path './.git/*' -exec clang-format -i {} +

