/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 19:00:16 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/21 10:55:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_command	*parse_input(const char *input)
{
	t_command	*cmd;
	char		**tokens;

	tokens = ft_split(input, ' ');
	if (!tokens || !tokens[0])
		return (NULL);
	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->cmd_name = ft_strdup(tokens[0]);
	cmd->args = tokens;
	cmd->input_file = NULL;
	cmd->output_file = NULL;
	cmd->pipe = 0;
	cmd->append_mode = 0;
	cmd->heredoc_delim = NULL;
	cmd->error_pipe = 0;
	cmd->next = NULL;
	cmd->exit_status = 0;
	return (cmd);
}

void	simulate_command(const char *input, t_env *env_list)
{
	t_command	*cmd;

	cmd = parse_input(input);
	if (!cmd)
	{
		printf("Error parsing input.\n");
		return ;
	}
	if (!try_execute_builtin(cmd, &env_list))
		execute_command(cmd, env_list);
	free_command(cmd);
}
