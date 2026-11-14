SOURCES = ft_atoi.c ft_bzero.c ft_calloc.c ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c ft_itoa.c ft_memchr.c ft_memcmp.c ft_memcpy.c ft_memmove.c ft_memset.c ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putstr_fd.c ft_split.c ft_strchr.c ft_strdup.c ft_striteri.c ft_strjoin.c ft_strlcat.c ft_strlcpy.c ft_strlen.c ft_strmapi.c ft_strncmp.c ft_strnstr.c ft_strrchr.c ft_strtrim.c ft_substr.c ft_tolower.c ft_toupper.c

OBJECTS = $(patsubst %.c,%.o,$(SOURCES))
NAME=libft.a
CC=cc
CFLAGS= -Wall -Wextra -Werror

all: $(NAME)
$(NAME): $(OBJECTS) libft.h
	ar rcs $(NAME) $(OBJECTS) 
%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	-rm -f $(OBJECTS) 
fclean: clean
	-rm -f $(NAME)
re: fclean all

.PHONY: all clean fclean re

SOURCES_BONUS = ft_lstadd_back_bonus.c ft_lstadd_front_bonus.c ft_lstclear_bonus.c ft_lstdelone_bonus.c ft_lstiter_bonus.c ft_lstlast_bonus.c ft_lstmap_bonus.c ft_lstnew_bonus.c ft_lstsize_bonus.c
OBJECTS_BONUS = $(patsubst %.c,%.o,$(SOURCES_BONUS))

bonus: $(NAME) $(OBJECTS_BONUS) libft.h
	ar rcs $(NAME) $(OBJECTS_BONUS)

clean_bonus:
	-rm -f $(OBJECTS_BONUS)
fclean_bonus: fclean clean_bonus

re_bonus: fclean_bonus bonus

.PHONY: bonus clean_bonus fclean_bonus re_bonus

SONAME=libft.so
so:
	-rm -f $(OBJECTS) $(OBJECTS_BONUS)
	$(CC) $(CFLAGS) -c -fPIC $(SOURCES) $(SOURCES_BONUS) 
	$(CC) -shared -o $(SONAME) -Wl,-soname $(OBJECTS) $(OBJECTS_BONUS)
	-rm -f $(OBJECTS) $(OBJECTS_BONUS)
.PHONY:so
