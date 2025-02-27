/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:33:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/24 16:05:05 by xlebecq          ###   ########.fr       */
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

typedef struct s_shell	t_shell;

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

/* Export + utils */

int			valid_identifier(const char *str);
int			display_export_error(const char *arg);
void		handle_export_plus(t_env **env_list, const char *arg);
void		update_or_add_env(t_env **env_list, const char *arg);
void		update_or_add_env_plus(t_env **env_list,
				const char *key, const char *to_append);

#endif
