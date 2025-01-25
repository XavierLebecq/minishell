/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:24:24 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"

static t_command	*create_command(char **tokens)
{
	t_command	*cmd;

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

static t_command	*parse_input(const char *input)
{
	t_command	*cmd;
	char		**tokens;

	tokens = ft_split(input, ' ');
	if (!tokens || !tokens[0])
	{
		free_str_array(tokens);
		return (NULL);
	}
	cmd = create_command(tokens);
	if (!cmd)
		free_str_array(tokens);
	return (cmd);
}

void	simulate_command(const char *input, t_shell *shell)
{
	t_command	*cmd;

	cmd = parse_input(input);
	if (!cmd)
	{
		ft_putstr_fd("error parsing input.\n", STDERR_FILENO);
		shell->exit_status = 2;
		return ;
	}
	if (!try_execute_builtin(cmd, shell))
		execute_command(cmd, shell);
	shell->exit_status = cmd->exit_status;
	free_command(cmd);
}
