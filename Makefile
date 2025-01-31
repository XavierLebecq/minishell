# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2025/01/31 19:30:14 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
#                               CONFIGURATION                                  #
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

# **************************************************************************** #
#                               SOURCES FILES                                  #
# **************************************************************************** #

MAIN_FILE = \
	main.c

SRC_UTILS = \
	utils/utils.c \
	utils/utils_free.c

SRC_ENV = \
	env_list/env_list_init.c \
	env_list/env_utils.c \
	env_list/env_conversion.c \
	env_list/env_list_manip.c \
	env_list/env_sort.c \
	env_list/env_print.c

SRC_PARSING = \
	parsing/simple_parser.c \
	parsing/parser_list_builder.c \
	parsing/parse_redirections.c \
	parsing/parse_token_loop.c

SRC_BUILTINS = \
	builtins/pwd.c \
	builtins/echo.c \
	builtins/exit.c \
	builtins/unset.c \
	builtins/env.c \
	builtins/cd.c \
	builtins/export.c \
	builtins/export_utils.c \
	builtins/builtins.c

SRC_EXEC = \
	execution/prompt.c \
	execution/execute_command.c \
	execution/child_process.c \
	execution/redirections.c \
	execution/execute_pipeline.c \
	execution/utils_pipeline.c \
	execution/utils_execution_pipeline.c \
	execution/find_executable.c \
	execution/exec_single_no_pipe.c

SRC_FILES = \
	$(MAIN_FILE) \
	$(SRC_UTILS) \
	$(SRC_ENV) \
	$(SRC_PARSING) \
	$(SRC_BUILTINS) \
	$(SRC_EXEC) \
			
SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

# **************************************************************************** #
#                                  TARGETS                                     #
# **************************************************************************** #

all: $(LIBFT) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -L$(LIBFT_DIR) -lft $(LIBS) -o $(NAME)
	@echo "$(BLUE)[LINK]$(RESET) $(GREEN)$(NAME) successfully built.$(RESET)"

# **************************************************************************** #
#                           OBJECT COMPILATION RULE                            #
# **************************************************************************** #

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "$(BLUE)[CC]$(RESET) compiling $<"

# **************************************************************************** #
#                                 CLEANING                                     #
# **************************************************************************** #

clean:
	$(MAKE) clean -C $(LIBFT_DIR)
	$(RM) -r $(OBJS_DIR)
	@echo "$(GREEN)Cleaned object files.$(RESET)"

fclean: clean
	$(MAKE) fclean -C $(LIBFT_DIR)
	$(RM) $(NAME)
	@echo "$(GREEN)Fully cleaned $(NAME).$(RESET)"

re: fclean all

# **************************************************************************** #
#                                 DEBUGGING                                    #
# **************************************************************************** #

run: all
	@echo "$(GREEN)Starting $(NAME)...$(RESET)"
	./$(NAME)

valgrind: $(NAME)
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

# **************************************************************************** #
#                                 DEPENDENCY                                   #
# **************************************************************************** #

-include $(OBJS:.o=.d)

# **************************************************************************** #
#                               PHONY TARGETS                                  #
# **************************************************************************** #

.PHONY: all clean fclean re run valgrind asan norm

