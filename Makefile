# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2025/06/02 14:24:40 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD -Wunused-function -g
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
	main.c \

SRC_UTILS = \
	utils/utils.c \
	utils/utils_free.c \
	signals.c

SRC_ENV = \
	env_list/env_list_init.c \
	env_list/env_utils.c \
	env_list/env_conversion.c \
	env_list/env_list_manip.c \
	env_list/env_sort.c \
	env_list/env_print.c \
	env_list/env_shlvl.c \
	env_list/env_list_new_node.c

SRC_LEXER = \
	lexer/lexer.c \
	lexer/lexer_scanner.c \
	lexer/lexer_scanner_extra.c \
	lexer/lexer_utils.c \
	lexer/expansions_helpers.c \
	lexer/expansions_dollars.c \
	lexer/expansions_dollars2.c \
	lexer/expansions_tilde.c \
	lexer/read_word.c \
	lexer/read_nquote_part.c \
	lexer/handle_nquote_dollar.c \
	lexer/handle_nquote.c

SRC_PARSING = \
	parsing/parser.c \
	parsing/parser_utils2.c \
	parsing/parser_utils3.c \
	parsing/parser_utils_redir.c \
	parsing/parser_utils_pipe.c \
	parsing/parser_utils.c \
	parsing/parse_redir_assign.c \
	parsing/handle_dollar.c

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
	builtins/export_utils2.c \
	builtins/builtins.c \
	builtins/builtins_exec.c \
	builtins/cd_utils.c \
	builtins/cd_utils2.c

SRC_EXEC = \
	execution/execute_command.c \
	execution/child_process.c \
	execution/redirections.c \
	execution/execute_pipeline.c \
	execution/utils_pipeline.c \
	execution/utils_execution_pipeline.c \
	execution/find_executable.c \
	execution/multiline_input.c \
	execution/execute_pipeline_dup.c \
	execution/utils_redirections.c \
	execution/child_process2.c \
	execution/dup2.c

SRC_FILES = \
	$(MAIN_FILE) \
	$(SRC_LEXER) \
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
	$(RM) -r $(OBJS_DIR)
	@echo "$(GREEN)Cleaned object files.$(RESET)"

	$(RM) $(NAME)
	@echo "$(GREEN)Fully cleaned $(NAME).$(RESET)"

re: fclean all

run: all
	@echo "$(GREEN)Starting $(NAME)...$(RESET)"
	./$(NAME)

valgrind: fclean
	@$(MAKE) CFLAGS="$(CFLAGS) -g3"
	@valgrind --suppressions=./tests/readline_leaks_supp.txt --leak-check=full \
	--show-leak-kinds=all --track-fds=yes --track-origins=yes \
	--trace-children=yes --show-reachable=yes --num-callers=20 ./$(NAME)

asan: $(LIBFT) $(NAME)
	@$(CC) $(CFLAGS) -g3 -fsanitize=address,leak,undefined $(OBJS) \
	-L$(LIBFT_DIR) -lft $(LIBS) -o $(NAME)
	@./$(NAME)

norm:
	norminette $(SRCS_DIR) $(HEADER_DIR) $(LIBFT_DIR)

clangd:
	@echo -en			\
	"CompileFlags:\n"	\
	"  Add:\n"			\
	"    - \"-Wall -Wextra -Werror\"\n"	\
	"    - \"-I"$(shell pwd)"/includes\"\n"	\
	"    - \"-I"$(shell pwd)"/libft\"\n"	\
	"    - \"-xc\"\n"	\
	> .clangd

-include $(OBJS:.o=.d)

.PHONY: all clean fclean re run valgrind asan norm

