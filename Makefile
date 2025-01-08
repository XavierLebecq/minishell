# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2025/01/08 10:04:32 by xlebecq          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


#==============================================================================#
#                               CONFIGURATION                                  #
#==============================================================================#

NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -MMD
RM = rm -f


# Directories
HEADER_DIR = ./header/
SRCS_DIR = ./srcs/
OBJS_DIR = .objs/


# Libraries
LIBS = -lreadline

CFLAGS += -I$(HEADER_DIR)


#==============================================================================#
#                               SOURCES & OBJS                                 #
#==============================================================================#


SRC_FILES = main.c \
			execution/display.c \
			execution/execute.c \
			utils/utils.c \
			utils/utils2.c \
			builtins/pwd.c
			

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))


#==============================================================================#
#                                  TARGETS                                     #
#==============================================================================#


all: $(NAME)


$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS) 


#==============================================================================#
#                             OBJECT COMPILATION                               #
#==============================================================================#


$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@) && echo -e "\033[32mCreating directory: $(dir $@)\033[0m"
	$(CC) $(CFLAGS) -c $< -o $@ && echo -e "\033[32mCompiled $<\033[0m"

#==============================================================================#
#                                 CLEANING                                     #
#==============================================================================#


clean:
	@echo "\033[32mCleaning up object files and directories...\033[0m"
	$(RM) -r $(OBJS_DIR)

fclean: clean
	@echo "\033[32mRemoving executable file $(NAME)...\033[0m"
	$(RM) $(NAME)

re: fclean all


#==============================================================================#
#                                 EXECUTION                                    #
#==============================================================================#


run: all
	./$(NAME)


#==============================================================================#
#                                 DEBUGGING                                    #
#==============================================================================#


valgrind: $(NAME)
	$(CC) $(CFLAGS) -g3 $(OBJS) -o $(NAME) $(LIBS)
	valgrind --suppressions=./tests/readline_leaks_supp.txt --leak-check=full \
	--show-leak-kinds=all --track-fds=yes --track-origins=yes \
	--trace-children=yes \
	--num-callers=20 ./$(NAME)

asan: $(NAME)
	$(CC) $(CFLAGS) -g3 -fsanitize=address,leak,undefined $(OBJS) -o $(NAME) $(LIBS) 
	./$(NAME)

#==============================================================================#
#                              DEPENDENCY FILES                                #
#==============================================================================#


-include $(OBJS:.o=.d)


#==============================================================================#
#                               PHONY TARGETS                                  #
#==============================================================================#


.PHONY: all clean fclean re run valgrind asan
