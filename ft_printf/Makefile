
CC = cc
CFLAGS = -Wall -Werror -Wextra -g
NAME = libftprintf.a

SOURCES = \
	ft_printf.c \
	conversion.c \
	src/ft_hex.c \
	src/ft_itoa.c \
	src/ft_putchar_fd.c \
	src/ft_putstr_fd.c \
	src/ft_strlen.c \
	src/ft_calloc.c \
	src/ft_bzero.c \
	src/ft_float.c \
	src/ft_bin.c

OBJECTS = $(SOURCES:.c=.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	ar rcs $(NAME) $(OBJECTS)

%.o: %.c ft_printf.h 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJECTS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
