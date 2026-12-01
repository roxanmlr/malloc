ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME			= libft_malloc.so
NAME_HOST		= libft_malloc_$(HOSTTYPE).so
CC			= cc
CFLAGS			= -Wall -Wextra -Werror -g
LDFLAGS			= -shared -g
LIBFT_DIR		= src/libft/
LIBFT_HELPER		= $(addprefix $(LIBFT_DIR),ft_memset.c ft_memmove.c ft_putstr_fd.c ft_putnbr_fd.c ft_putchar_fd.c ft_strlen.c ft_puthex_fd.c)
MALLOC_SOURCES		= $(addprefix src/,malloc.c realloc.c free.c show_alloc_mem.c) $(LIBFT_HELPER)
MALLOC_HEADERS		= $(addprefix src/,malloc.h)
BUILD_DIR		= build/
MALLOC_OBJECTS		= $(addprefix $(BUILD_DIR),$(patsubst %.c,%.o,$(MALLOC_SOURCES)))

all: $(NAME)

$(NAME): $(NAME_HOST)
	ln -sfv $(NAME_HOST) $(NAME)

$(NAME_HOST): $(MALLOC_OBJECTS)
	$(CC) $(LDFLAGS)  $^ -o $@

$(MALLOC_OBJECTS):$(BUILD_DIR)%.o : %.c
	mkdir -p "$$(dirname $@)"
	$(CC) $(CFLAGS) -fpic -c $^ -o $@
clean:
	rm -rf $(BUILD_DIR)
fclean: clean
	rm -rf $(NAME) $(NAME_HOST)
re: fclean all

.PHONY: all clean fclean re

test0.elf: test/test0.c
	$(CC) $^ -L. -lft_malloc -Wl,-rpath,'$$ORIGIN' -g -Wall -Wextra -Werror -o $@
f:
	find . -type f \( -name "*.c" -o -name "*.h" \) -not -path './$(LIBFT_DIR)*' -not -path './.git/*' -exec clang-format -i {} +
