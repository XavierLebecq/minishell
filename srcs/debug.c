/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 09:32:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 13:53:52 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_command_list(t_command *cmd)
{
	int		i;
	int		index = 0;

	while (cmd)
	{
		printf("======== t_command #%d ========\n", index++);
		printf("cmd_name      : %s\n", cmd->cmd_name ? cmd->cmd_name : "(null)");
		
		printf("args          : ");
		if (cmd->args)
		{
			i = 0;
			while (cmd->args[i])
			{
				printf("[%d] %s ", i, cmd->args[i]);
				i++;
			}
			printf("\n");
		}
		else
			printf("(null)\n");

		printf("input_file    : %s\n", cmd->input_file ? cmd->input_file : "(null)");
		printf("output_file   : %s\n", cmd->output_file ? cmd->output_file : "(null)");
		printf("heredoc_delim : %s\n", cmd->heredoc_delim ? cmd->heredoc_delim : "(null)");
		printf("pipe          : %d\n", cmd->pipe);
		printf("append_mode   : %d\n", cmd->append_mode);
		printf("error_pipe    : %d\n", cmd->error_pipe);
		printf("exit_status   : %d\n", cmd->exit_status);
		printf("===============================\n\n");

		cmd = cmd->next;
	}
}

void	print_tokens(t_token *head)
{
	int		i;
	t_token	*cur;

	cur = head;
	i = 0;
	printf("====== Liste des t_token ======\n");
	while (cur)
	{
		printf("[%d] value = \"%s\" | type = ", i, cur->value);
		if (cur->type == TOK_WORD)
			printf("WORD");
		else if (cur->type == TOK_PIPE)
			printf("PIPE");
		else if (cur->type == TOK_REDIR_IN)
			printf("REDIR_IN");
		else if (cur->type == TOK_REDIR_OUT)
			printf("REDIR_OUT");
		else if (cur->type == TOK_APPEND)
			printf("APPEND");
		else if (cur->type == TOK_HEREDOC)
			printf("HEREDOC");
		else if (cur->type == TOK_ERROR)
			printf("ERROR");
		else
			printf("UNKNOWN");
		printf("\n");
		cur = cur->next;
		i++;
	}
	printf("================================\n\n");
}

