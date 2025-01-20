/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/19 14:27:20 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/*----------------------------------------------------------------------------*/
/*                                 INCLUDES                                   */
/*----------------------------------------------------------------------------*/

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <limits.h>

# include "libft.h"
# include "parser.h"
# include "builtins.h"
# include "execute.h"
# include "env.h"

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

// Environment list functions

t_env		*env_new_node(const char *key, const char *value);
char		*get_key(const char *env_str);
char		*get_value(const char *env_str);
void		env_add_back(t_env **lst, t_env *new_node);
t_env		*env_init_list(char **envp);
t_env		*create_env_node(char *env_str);
char		**convert_env_list_to_array(t_env *env_list);
char		*get_env_value(t_env *env_list, const char *key);
void		free_env_list(t_env **env);

// Prompt handling functions
int			handle_prompt_iteration(const char *user, t_env *env_list);
int			ft_prompt_loop(t_env *env_list);

// Utility functions
int			ft_strcmp(const char *s1, const char *s2);
int			is_numeric(const char *str);
long long	ft_atoll(const char *str);
char		*ft_strncpy(char *dest, const char *src, size_t n);

void		free_command(t_command *cmd);


#endif /* MINISHELL_H */
