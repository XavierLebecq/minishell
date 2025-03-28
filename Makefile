# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2025/03/28 06:39:43 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = gcc
CFLAGS = -Wall -Wextra -Werror -MMD
RM = rm -f

HEADER_DIR = ./includes/
LIBFT_DIR = ./libft/
SRCS_DIR = ./srcs/
OBJS_DIR = .objs/

LIBS = -lreadline
LIBFT = $(LIBFT_DIR)/libft.a

CFLAGS += -I$(HEADER_DIR) -I$(LIBFT_DIR)

BLUE  = \033[34m
GREEN = \033[32m
RESET = \033[0m

MAIN_FILE = \
	main.c

SRC_UTILS = \
	utils/utils.c \
	utils/utils_free.c \
	utils/close_fd.c

SRC_ENV = \
	env_list/env_list_init.c \
	env_list/env_utils.c \
	env_list/env_conversion.c \
	env_list/env_list_manip.c \
	env_list/env_sort.c \
	env_list/env_print.c

SRC_PARSING = \
	parsing/simple_parser.c \
	parsing/simple_parser_utils.c \
	parsing/simple_parser_utils_redir.c \
	parsing/simple_parser_utils_pipe.c \
	parsing/parser_utils.c \
	parsing/lexer/lexer_main.c \
	parsing/lexer/lexer_scanner.c \
	parsing/lexer/lexer_scanner_extra.c \
	parsing/lexer/lexer_utils.c \
	parsing/expansions/expansions_args.c \
	parsing/expansions/expansions_dollars.c \
	parsing/expansions/expansions_dollars2.c \
	parsing/expansions/expansions_tilde.c \
	parsing/expansions/expansions_helpers.c

SRC_BUILTINS = \
	builtins/pwd.c \
	builtins/echo.c \
	builtins/exit.c \
	builtins/exit_utils.c \
	builtins/unset.c \
	builtins/env.c \
	builtins/cd.c \
	builtins/export.c \
	builtins/export_utils.c \
	builtins/builtins.c \
	builtins/builtins_exec.c \
	builtins/builtins_exec_utils.c

SRC_EXEC = \
	execution/prompt.c \
	execution/prompt_utils.c \
	execution/execute_command.c \
	execution/child_process.c \
	execution/redirections.c \
	execution/execute_pipeline.c \
	execution/utils_pipeline.c \
	execution/utils_execution_pipeline.c \
	execution/find_executable.c \
	execution/exec_single_no_pipe.c \
	execution/multiline_input.c \
	execution/execute_pipeline_dup.c

SRC_FILES = \
	$(MAIN_FILE) \
	$(SRC_UTILS) \
	$(SRC_ENV) \
	$(SRC_PARSING) \
	$(SRC_BUILTINS) \
	$(SRC_EXEC) \
			
SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

all: $(LIBFT) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft $(LIBS) -o $(NAME)
	@echo "$(BLUE)[LINK]$(RESET) $(GREEN)$(NAME) successfully built.$(RESET)"

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(BLUE)[CC]$(RESET) compiling $<"

clean:
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) -r $(OBJS_DIR)
	@echo "$(GREEN)Cleaned object files.$(RESET)"

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)
	@echo "$(GREEN)Fully cleaned $(NAME).$(RESET)"

re: fclean all

run: all
	@echo "$(GREEN)Starting $(NAME)...$(RESET)"
	./$(NAME)

valgrind: $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) -g3 $(OBJS) -o $(NAME) $(LIBS) -L$(LIBFT_DIR) -lft
	@valgrind --suppressions=./tests/readline_leaks_supp.txt --leak-check=full \
	--show-leak-kinds=all --track-fds=yes --track-origins=yes \
	--trace-children=yes --num-callers=20 ./$(NAME)

asan: $(LIBFT) $(NAME)
	@$(CC) $(CFLAGS) -g3 -fsanitize=address,leak,undefined $(OBJS) \
	-L$(LIBFT_DIR) -lft $(LIBS) -o $(NAME)
	@./$(NAME)

norm:
	norminette $(SRCS_DIR) $(HEADER_DIR) $(LIBFT_DIR)

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re run valgrind asan norm

