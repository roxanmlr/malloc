ifeq ($(HOSTTYPE),)
	HOSTTYPE := $(shell uname -m)_$(shell uname -s)
endif
NAME := libft_malloc_$(HOSTTYPE).so
LINK_NAME := libft_malloc.so
LDFLAGS := -Wall -Werror -Wextra -shared -fPIC -g
SOURCES := $(addprefix src/,malloc.c) $(addprefix libft/,ft_memset.c)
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

basic_test: test/basic.c | $(LINK_NAME)
	$(CC) $^  -g -L . -l ft_malloc -Wl,-rpath,. -fpic -o $@
suppr:
	rm -f *_test
