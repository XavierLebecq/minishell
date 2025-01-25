/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:33:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 18:37:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

/*----------------------------------------------------------------------------*/
/*                                INCLUDES                                    */
/*----------------------------------------------------------------------------*/

# include "parser.h"
# include "minishell.h"

/*----------------------------------------------------------------------------*/
/*                                STRUCTURE                                   */
/*----------------------------------------------------------------------------*/

typedef struct s_shell t_shell;

typedef struct s_builtin
{
	char	*name;
	void	(*func)(t_command *cmd, t_shell *shell);
}	t_builtin;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

/* Builtin prototypes */

void		ft_pwd(t_command *cmd, t_shell *shell);
void		ft_exit(t_command *cmd, t_shell *shell);
void		ft_echo(t_command *cmd, t_shell *shell);
void		ft_unset(t_command *cmd, t_shell *shell);
void		ft_env(t_command *cmd, t_shell *shell);
void		ft_cd(t_command *cmd, t_shell *shell);
void		ft_export(t_command *cmd, t_shell *shell);

/* Table + function to identify and execute a builtin */

t_builtin	*get_builtins(void);
int			try_execute_builtin(t_command *cmd, t_shell *shell);

#endif
