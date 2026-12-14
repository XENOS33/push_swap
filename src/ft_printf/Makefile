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
	@:

$(NAME): $(OBJECTS)
	@echo "  AR      $(NAME)"
	@ar rcs $(NAME) $(OBJECTS)

%.o: %.c ft_printf.h
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "ft_printf objects"
	@rm -rf $(OBJECTS)

fclean: clean
	@printf "\033[32m  CLEAN   \033[0m%s\n" "$(NAME)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re