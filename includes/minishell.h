/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 10:31:04 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef MINISHELL_H
# define MINISHELL_H


/*----------------------------------------------------------------------------*/
/*                                 INCLUDES                                   */
/*----------------------------------------------------------------------------*/

/* System Libraries (Standard Libraries) */

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <limits.h>


/* Local libraries (Project-Specific Libraries) */

# include "libft.h"
# include "parser.h"
# include "builtins.h"
# include "execute.h"
# include "env.h"


/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/


/* Prompt handling functions */

int			handle_prompt_iteration(const char *user, t_env *env_list);
int			ft_prompt_loop(t_env *env_list);

/* Utility functions */

int			ft_strcmp(const char *s1, const char *s2);
int			is_numeric(const char *str);
long long	ft_atoll(const char *str);
char		*ft_strncpy(char *dest, const char *src, size_t n);

/* Command cleaning */

void		free_command(t_command *cmd);


#endif /* MINISHELL_H */
