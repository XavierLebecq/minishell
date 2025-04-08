/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 02:55:34 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/08 10:58:30 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_empty_command(t_command *c)
{
	return (c && !c->cmd_name && !c->input_file && !c->output_file
		&& !c->heredoc_delim && !c->next);
}

t_command	*init_command(void)
{
	t_command	*cmd;

	cmd = ft_calloc(sizeof(t_command), 1);
	if (!cmd)
		return (NULL);
	cmd->cmd_name = NULL;
	cmd->args = NULL;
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

int	parse_error_token(t_token *tmp, t_command *cmd_list, t_shell *shell)
{
	(void)cmd_list;
	shell->exit_status = 2;
	if (ft_strcmp(tmp->value, "<>") == 0)
		ft_putstr_fd("bash: syntax error near unexpected token `new line'\n",
			STDERR_FILENO);
	else
	{
		ft_putstr_fd("bash: syntax error near unexpected token `",
			STDERR_FILENO);
		ft_putstr_fd(tmp->value, STDERR_FILENO);
		ft_putstr_fd("'\n", STDERR_FILENO);
	}
	return (0);
}

void	apply_pipeline_and_status(t_command *cmds, t_shell *shell)
{
	expand_all_commands(cmds, shell);
	execute_pipeline(cmds, shell);
	if (cmds)
		shell->exit_status = cmds->exit_status;
	else
		shell->exit_status = 1;
	//printf("==== shell->exit_status = %d ====\n\n", shell->exit_status);
	//printf("==== cmd_list->exit_status = %d ====\n\n", cmds->exit_status);
	free_command_list(cmds);
}
