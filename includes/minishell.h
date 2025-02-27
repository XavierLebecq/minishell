/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/27 02:50:38 by xlebecq          ###   ########.fr       */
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
# include "execute.h"
# include "env.h"
# include "lexer.h"

/*----------------------------------------------------------------------------*/
/*                                 STRUCTURE                                  */
/*----------------------------------------------------------------------------*/

typedef struct s_shell
{
	t_env	*env_list;
	int		exit_status;
}	t_shell;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

/* Prompt handling functions */

int			ft_prompt_loop(t_shell *shell);

/* Utility functions */

int			ft_strcmp(const char *s1, const char *s2);
long long	ft_atoll(const char *str);
char		*ft_strncpy(char *dest, const char *src, size_t n);

/* Command cleaning */

void		free_command(t_command *cmd);
void		free_str_array(char **env_array);
void		free_command_list(t_command *lst);

#endif
