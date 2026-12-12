ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME := libft_malloc_$(HOSTTYPE).so
LINK_NAME := libft_malloc.so
LDFLAGS := -Wall -Werror -Wextra -shared -fPIC -g
LIBFT_SOURCES := $(addprefix libft/ft_, atoi.c bzero.c isdigit.c memset.c memmove.c putchar_fd.c putnbr_fd.c putstr_fd.c strchr.c strlen.c  )
FT_PRINTF_SOURCES := $(wildcard ft_printf/*.c) 
SOURCES := $(addprefix src/,free.c malloc.c realloc.c show_alloc_mem.c malloc_large.c malloc_zone.c) $(FT_PRINTF_SOURCES) $(LIBFT_SOURCES)
HEADERS := $(addprefix src/,malloc.h malloc_internal.h)

all: $(LINK_NAME)
$(LINK_NAME): $(NAME)
	ln -svf $^ $@
$(NAME): $(SOURCES) $(HEADERS)
	$(CC) $(LDFLAGS) $(SOURCES) -o $@
clean:
	rm -f $(NAME)
fclean: clean
	rm -f $(LINK_NAME)
re: fclean all
.PHONY: all clean fclean re

test%.elf:test/test%.c
	$(CC) $^ -g -I src/ -L . -l ft_malloc -Wl,-rpath,. -fpic -o $@

t_clean:
	rm -f test*.elf

basic_test: test/basic.c | $(LINK_NAME)
	$(CC) $^  -g -L . -l ft_malloc -Wl,-rpath,. -fpic -o $@
suppr:
	rm -f *_test
.PHONY: f
f:
	indent -linux src/*.c src/*.h test/*.c && find -name '*~' -delete
