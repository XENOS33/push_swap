
CC = cc
CFLAGS = -Wall -Werror -Wextra -g -fsanitize=undefined
NAME = push_swap.a

OBJ_DIR = bin

SOURCES = \
	ft_printf/ft_printf.c \
	ft_printf/conversion.c \
	ft_printf/src/ft_hex.c \
	ft_printf/src/ft_itoa.c \
	ft_printf/src/ft_putchar_fd.c \
	ft_printf/src/ft_putstr_fd.c \
	ft_printf/src/ft_strlen.c \
	ft_printf/src/ft_calloc.c \
	ft_printf/src/ft_bzero.c \
	bench.c \
	bubble_sort_alg.c \
	chunck_based_algo.c \
	disorder.c \
	do_op.c \
	main.c \
	parser.c \
	push_swap_utils.c \
	stack_ops.c

OBJECTS = $(addprefix $(OBJ_DIR)/, $(SOURCES:.c=.o))

all: $(NAME)

$(NAME): $(OBJECTS)
	ar rcs $(NAME) $(OBJECTS)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) a.out

re: fclean all

.PHONY: all clean fclean re
