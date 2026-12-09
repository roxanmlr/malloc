LIBFT_DIR	=	./libft
LIBFT		=	$(LIBFT_DIR)/libft.a
CC			=	cc
CFLAGS		=	-Wall -Wextra -Werror
DFLAGS		=	
NAME		=	libftprintf.a
HEADERS		=	ft_helper.h ft_printf.h ft_utils.h
SOURCES		=	ft_flags.c ft_helper.c ft_printf.c ft_print_val.c ft_print_with_flags.c ft_utils.c ft_val_len.c
OBJECTS		=	$(patsubst %.c,%.o,$(SOURCES))

all: $(NAME)

$(NAME): $(LIBFT) $(OBJECTS) $(HEADERS)
	-cp $(LIBFT) $(NAME) && \
	ar rcs $(NAME) $(OBJECTS)

$(LIBFT):
	cd $(LIBFT_DIR) && make all
%.o:%.c
	$(CC) $(CFLAGS) $(DFLAGS) -c $^
clean:
	-cd $(LIBFT_DIR) && make fclean
	-rm -rf $(OBJECTS)
fclean: clean
	-rm -f $(NAME)
re: fclean all
bonus: all
.PHONY: all clean re fclean bonus
