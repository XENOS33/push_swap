CC = cc
CFLAGS = -Wall -Werror -Wextra -g -fsanitize=undefined
NAME = push_swap.a
EXEC = push_swap

OBJ_DIR = bin
PRINTF_DIR = ft_printf
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a

SOURCES = \
	bench.c \
	ft_selection_sort.c \
	chunck_based_algo.c \
	ft_disorder.c \
	do_op.c \
	main.c \
	parser.c \
	push_swap_utils.c \
	stack_ops.c \
	ft_radix_sort.c \
	ft_normalise.c \
	ft_parser_utils.c \
	ft_split.c

OBJECTS = $(addprefix $(OBJ_DIR)/, $(SOURCES:.c=.o))

all: $(EXEC)
	@:

$(EXEC): $(NAME) $(PRINTF_LIB)
	@printf "┏━┓╻ ╻┏━┓╻ ╻   ┏━┓╻ ╻┏━┓┏━┓\n"
	@printf "┣━┛┃ ┃┗━┓┣━┫   ┗━┓┃╻┃┣━┫┣━┛\n"
	@printf "╹  ┗━┛┗━┛╹ ╹╺━╸┗━┛┗┻┛╹ ╹╹  \n"
	@printf "  LD      push_swap\n"
	@$(CC) $(CFLAGS) $(NAME) $(PRINTF_LIB) -o $(EXEC)

$(NAME): $(OBJECTS)
	@echo "  AR      $(NAME)"
	@ar rcs $(NAME) $(OBJECTS)

$(PRINTF_LIB):
	@echo "  MAKE    $(PRINTF_DIR)"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "$(OBJ_DIR)"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) clean
	@rm -rf $(OBJ_DIR)

fclean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "$(OBJ_DIR)"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) fclean
	@rm -rf $(OBJ_DIR) $(NAME) $(EXEC) a.out

re: fclean all

.PHONY: all clean fclean re