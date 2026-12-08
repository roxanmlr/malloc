ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME := libft_malloc_$(HOSTTYPE).so
LINK_NAME := libft_malloc.so
LDFLAGS := -Wall -Werror -Wextra -shared -fPIC -g
SOURCES := src/malloc.c libft/ft_memset.c

all: $(LINK_NAME)
$(LINK_NAME): $(NAME)
	ln -s $^ $@
$(NAME): $(SOURCES)
	$(CC) $(LDFLAGS) $^ -o $@
clean:
	rm -f $(NAME)
fclean: clean
	rm -f $(LINK_NAME)
re: fclean all
.PHONY: all clean fclean re

basic_test: test/basic.c | $(LINK_NAME)
	$(CC) $^  -L . -l ft_malloc -Wl,-rpath,. -fpic -o $@

