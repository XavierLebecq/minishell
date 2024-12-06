# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2024/12/06 18:24:55 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc

C_FLAGS = -Wall -Wextra -Werror

RM = rm -f


HEADER_DIR = ./header/

SRCS_DIR = ./srcs/

OBJS_DIR = .objs/



C_FILES = main.c display.c

SRCS = $(addprefix $(SRCS_DIR), $(C_FILES))

OBJS = $(addprefix $(OBJS_DIR), $(C_FILES:.c=.o))

INCLUDES = -I$(HEADER_DIR)

LIBS = -lreadline


all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(C_FLAGS) $(OBJS) -o $(NAME) $(INCLUDES) $(LIBS)

$(OBJS_DIR)%.o: $(SRCS_DIR)%.c | $(OBJS_DIR)
	$(CC) $(C_FLAGS) -c $< -o $@ $(INCLUDES)

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)

clean:
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run: fclean all
	./$(NAME)

debug: $(NAME)
	$(CC) $(CFLAGS) -g3 $(OBJS) -o $(NAME) $(INCLUDES) $(LIBS)
	valgrind --suppressions=./tests/readline_leaks_supp.txt --leak-check=full --show-leak-kinds=all ./$(NAME)

.PHONY: all clean fclean re run exec
