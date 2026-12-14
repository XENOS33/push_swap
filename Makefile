CC = cc
CFLAGS = -Wall -Werror -Wextra -g -fsanitize=undefined
NAME = push_swap.a
EXEC = push_swap
CHECKER = checker

OBJ_DIR = bin
PRINTF_DIR = src/ft_printf
PRINTF_LIB = $(PRINTF_DIR)/libftprintf.a

COMMON = \
	src/bench.c \
	src/ft_selection_sort.c \
	src/chunck_based_algo.c \
	src/ft_disorder.c \
	src/do_op.c \
	src/parser.c \
	src/push_swap_utils.c \
	src/stack_ops.c \
	src/ft_radix_sort.c \
	src/ft_normalise.c \
	src/ft_parser_utils.c \
	src/ft_split.c

SOURCES = $(COMMON) src/main.c

SOURCES_BONUS = $(COMMON) \
	src_bonus/checker.c \
	src_bonus/get_next_line_utils.c \
	src_bonus/get_next_line.c

OBJECTS = $(addprefix $(OBJ_DIR)/, $(SOURCES:.c=.o))
OBJECTS_BONUS = $(addprefix $(OBJ_DIR)/, $(SOURCES_BONUS:.c=.o))

all: $(EXEC)
	@:

bonus: $(CHECKER)

$(EXEC): $(OBJ_DIR)/src $(PRINTF_LIB) $(NAME)
	@printf "\033[33m┏━┓╻ ╻┏━┓╻ ╻   ┏━┓╻ ╻┏━┓┏━┓\n┣━┛┃ ┃┗━┓┣━┫   ┗━┓┃╻┃┣━┫┣━┛\n╹  ┗━┛┗━┛╹ ╹╺━╸┗━┛┗┻┛╹ ╹╹  \033[0m\n"
	@printf "\033[35m  LD      \033[0mpush_swap\n"
	@echo "\033[33mFor run the program:\033[0m"
	@printf "\033[32mshuf -i 0-9999 -n <number> > args.txt ; ./push_swap --flags/bench \$$(cat args.txt)\033[0m\n"
	@$(CC) $(CFLAGS) $(NAME) $(PRINTF_LIB) -o $(EXEC)

$(CHECKER): $(OBJ_DIR)/src_bonus $(OBJECTS_BONUS) $(PRINTF_LIB)
	@printf "\033[35m  LD      \033[0mchecker\n"
	@$(CC) $(CFLAGS) $(OBJECTS_BONUS) $(PRINTF_LIB) -o $(CHECKER)
	@printf "\033[33m┏━┓╻ ╻┏━┓╻ ╻   ┏━┓╻ ╻┏━┓┏━┓   ┏┓ ┏━┓┏┓╻╻ ╻┏━┓\n┣━┛┃ ┃┗━┓┣━┫   ┗━┓┃╻┃┣━┫┣━┛   ┣┻┓┃ ┃┃┗┫┃ ┃┗━┓\n╹  ┗━┛┗━┛╹ ╹╺━╸┗━┛┗┻┛╹ ╹╹  ╺━╸┗━┛┗━┛╹ ╹┗━┛┗━┛\033[0m\n"

$(NAME): $(OBJECTS)
	@printf "\033[31m  AR      \033[0m$(NAME)\n"
	@ar rcs $(NAME) $(OBJECTS)

$(PRINTF_LIB):
	@printf "\033[32m  CC      \033[0mlibftprintf\n"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) >/dev/null

$(OBJ_DIR)/src:
	@printf "\033[32m  CC      \033[0mpush_swap\n"
	@mkdir -p $@

$(OBJ_DIR)/src_bonus:
	@printf "\033[32m  CC      \033[0mchecker\n"
	@mkdir -p $@

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "push_swap objects"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) clean
	@rm -rf $(OBJ_DIR)

fclean:
	@printf "\033[32m  CLEAN   \033[0m%s\n" "push_swap objects"
	@$(MAKE) --no-print-directory -C $(PRINTF_DIR) fclean
	@printf "\033[32m  CLEAN   \033[0m%s\n" "$(NAME), $(EXEC) and $(CHECKER)"
	@rm -rf $(OBJ_DIR) $(NAME) $(EXEC) $(CHECKER) a.out

re: fclean all

.PHONY: all bonus clean fclean re