# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2024/12/06 22:40:47 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = cc
# Added -MMD to automatically generate header dependency files (.d)
CFLAGS = -Wall -Wextra -Werror -MMD -I$(HEADER_DIR)
RM = rm -f

HEADER_DIR = ./header/
SRCS_DIR = ./srcs/
OBJS_DIR = .objs/
LIBS = -lreadline

SRC_FILES = main.c \
			display.c
SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS) 
$(OBJS_DIR)%.o: $(SRCS_DIR)%.c | $(OBJS_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS_DIR):
	mkdir -p $(OBJS_DIR)

clean:
	$(RM) -r $(OBJS_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run: all
	./$(NAME)

debug: $(NAME)
	$(CC) $(CFLAGS) -g3 $(OBJS) -o $(NAME) $(LIBS)
	valgrind --suppressions=./tests/readline_leaks_supp.txt --leak-check=full --show-leak-kinds=all ./$(NAME)

# Includes the generated dependency files to track changes in header files
-include $(OBJS:.o=.d)

.PHONY: all clean fclean re run debug
