/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:33:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 10:46:17 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef BUILTINS_H
# define BUILTINS_H


/*----------------------------------------------------------------------------*/
/*                                INCLUDES                                    */
/*----------------------------------------------------------------------------*/

# include "parser.h"


/*----------------------------------------------------------------------------*/
/*                                STRUCTURE                                   */
/*----------------------------------------------------------------------------*/
/*
 * Structure associating a builtin name
 * with its corresponding function.
*/
 
typedef struct s_builtin
{
	char	*name;
	void	(*func)(t_command *cmd, t_env **env_list);
}	t_builtin;


/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

/* Builtin prototypes */;

void		ft_pwd(t_command *cmd, t_env **list);
void		ft_exit(t_command *cmd, t_env **list);
void		ft_echo(t_command *cmd, t_env **list);
void		ft_unset(t_command *cmd, t_env **list);
void		ft_env(t_command *cmd, t_env **list);
void		ft_cd(t_command *cmd, t_env **list);
void		ft_export(t_command *cmd, t_env **list);
 
/* Table + function to identify and execute a builtin */

t_builtin	*get_builtins(void);
int			try_execute_builtin(t_command *cmd, t_env **env_list);


#endif
