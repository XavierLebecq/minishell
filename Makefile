# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/12/05 01:04:23 by xlebecq           #+#    #+#              #
#    Updated: 2025/01/17 09:38:46 by xlebecq          ###   ########.fr        #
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
			env_list/env_list.c \
			env_list/env_utils.c \
			env_list/env_conversion.c \
			env_list/env_access.c \
			env_list/env_cleanup.c \
			execution/display.c \
			execution/execute.c \
			utils/utils.c \
			utils/utils2.c \
			utils/utils3.c \
			builtins/pwd.c \
			builtins/echo.c \
			builtins/exit.c \
			builtins/builtins.c
			

SRCS = $(addprefix $(SRCS_DIR), $(SRC_FILES))
OBJS = $(addprefix $(OBJS_DIR), $(SRC_FILES:.c=.o))


#==============================================================================#
#                                  TARGETS                                     #
#==============================================================================#


all: $(NAME)


$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LIBS)
	@echo "\33[32mSuccessfully created executable: $(NAME).\033[0m"
	@printf "\n"


#==============================================================================#
#                             OBJECT COMPILATION                               #
#==============================================================================#


$(OBJS_DIR)%.o: $(SRCS_DIR)%.c
	mkdir -p $(dir $@)
	@echo "\033[32mCreating directory: $(dir $@)\033[0m"	
	@printf "\n"
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "\033[32mCompiled $<\033[0m"
	@printf "\n"

#==============================================================================#
#                                 CLEANING                                     #
#==============================================================================#


clean:
	$(RM) -r $(OBJS_DIR)
	@echo "\033[32mCleaning up object files and directories...\033[0m"
	@printf "\n"

fclean: clean
	$(RM) $(NAME)
	@echo "\033[32mRemoving executable file $(NAME)...\033[0m"
	@printf "\n"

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
