CC = cc
CFLAGS = -Wall -Werror -Wextra -g -fsanitize=undefined
NAME = push_swap.a
EXEC = push_swap
CHECKER = checker

OBJ_DIR = bin
PRINTF_DIR = ft_printf
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a

COMMON = \
	bench.c \
	ft_selection_sort.c \
	chunck_based_algo.c \
	ft_disorder.c \
	do_op.c \
	parser.c \
	push_swap_utils.c \
	stack_ops.c \
	ft_radix_sort.c \
	ft_normalise.c \
	ft_parser_utils.c \
	ft_split.c

SOURCES = $(COMMON) main.c

SOURCES_BONUS = $(COMMON) \
	source_bonus/checker.c \
	source_bonus/get_next_line_utils.c \
	source_bonus/get_next_line.c

OBJECTS = $(addprefix $(OBJ_DIR)/, $(SOURCES:.c=.o))
OBJECTS_BONUS = $(addprefix $(OBJ_DIR)/, $(SOURCES_BONUS:.c=.o))

all: $(EXEC)
	@:

bonus: $(CHECKER)

$(EXEC): $(NAME) $(PRINTF_LIB)
	@printf "┏━┓╻ ╻┏━┓╻ ╻   ┏━┓╻ ╻┏━┓┏━┓\n"
	@printf "┣━┛┃ ┃┗━┓┣━┫   ┗━┓┃╻┃┣━┫┣━┛\n"
	@printf "╹  ┗━┛┗━┛╹ ╹╺━╸┗━┛┗┻┛╹ ╹╹  \n"
	@printf "  LD      push_swap\n"
	@$(CC) $(CFLAGS) $(NAME) $(PRINTF_LIB) -o $(EXEC)

$(CHECKER):	$(OBJECTS_BONUS) $(PRINTF_LIB)
	$(CC) $(CFLAGS) $(OBJECTS_BONUS) $(PRINTF_LIB) -o $(CHECKER)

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

<<<<<<< HEAD
fclean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "$(OBJ_DIR)"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) fclean
	@rm -rf $(OBJ_DIR) $(NAME) $(EXEC) a.out
=======
fclean: clean
	$(MAKE) -C $(PRINTF_DIR) fclean
	rm -f $(NAME) $(EXEC) $(CHECKER) a.out
>>>>>>> origin/jucourbe

re: fclean all

.PHONY: all clean fclean re bonus