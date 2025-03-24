/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_args.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 00:13:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 03:35:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*full_expand_arg(t_shell *shell, const char *arg)
{
	char	*tmp;
	char	*final;

	tmp = expand_dollars_in_string(shell, arg);
	if (!tmp)
		return (NULL);
	final = expand_tilde(shell, tmp);
	free(tmp);
	return (final);
}

static void	expand_args(t_shell *shell, char **args)
{
	int		i;
	char	*expanded;

	i = 0;
	while (args && args[i])
	{
		expanded = full_expand_arg(shell, args[i]);
		if (expanded)
		{
			free(args[i]);
			args[i] = expanded;
		}
		i++;
	}
}

static void	expand_command_name(t_command *cmd, t_shell *shell)
{
	char	*tmp;

	if (!cmd->cmd_name)
		return ;
	tmp = full_expand_arg(shell, cmd->cmd_name);
	free(cmd->cmd_name);
	cmd->cmd_name = tmp;
}

void	expand_all_commands(t_command *cmds, t_shell *shell)
{
	t_command	*curr;

	curr = cmds;
	while (curr)
	{
		expand_command_name(curr, shell);
		expand_args(shell, curr->args);
		curr = curr->next;
	}
}
