/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:33:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/21 17:08:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "parser.h"

typedef struct s_builtin
{
	char	*name;
	void	(*func)(t_command *cmd, t_env **env_list);
}	t_builtin;

void		ft_pwd(t_command *cmd, t_env **list);
void		ft_exit(t_command *cmd, t_env **list);
void		ft_echo(t_command *cmd, t_env **list);
void		ft_unset(t_command *cmd, t_env **list);
void		ft_env(t_command *cmd, t_env **list);
void		ft_cd(t_command *cmd, t_env **list);
void		ft_export(t_command *cmd, t_env **list);
t_builtin	*get_builtins(void);

int			try_execute_builtin(t_command *cmd, t_env **env_list);

#endif
