/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   .debug.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 09:32:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/28 19:48:01 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_command_list(t_command *cmd)
{
	int		i;
	int		index = 0;

	while (cmd)
	{
		printf("%s\n======== t_command %s#%d%s ========%s\n", CLR_BLUE, CLR_CYAN, index++, CLR_BLUE, CLR_RESET);
		printf("%scmd_name      : `%s%s%s`%s\n", CLR_YELLOW, CLR_GOLD, cmd->cmd_name ? cmd->cmd_name : "(null)", CLR_YELLOW, CLR_RESET);
		printf("%sargs          : %s", CLR_YELLOW, CLR_RESET);
		if (cmd->args)
		{
			i = 0;
			while (cmd->args[i])
			{
				if (i == 0) {
					printf("%s[%s%d%s] `%s%s%s` \n%s", CLR_YELLOW, CLR_GOLD, i, CLR_YELLOW, CLR_GOLD, cmd->args[i], CLR_YELLOW, CLR_RESET);
					i++;
				}
				else {
					printf("                %s[%s%d%s] `%s%s%s` \n%s", CLR_YELLOW, CLR_GOLD, i, CLR_YELLOW, CLR_GOLD, cmd->args[i], CLR_YELLOW, CLR_RESET);
					i++;
				}
			}
			printf("\n");
		}
		else
			printf("%s[%s0%s] `%s(null)%s` \n\n%s", CLR_YELLOW, CLR_GOLD, CLR_YELLOW, CLR_GOLD, CLR_YELLOW, CLR_RESET);

		printf("%sinput_file    : %s%s\n%s", CLR_YELLOW, CLR_GOLD, cmd->input_file ? cmd->input_file : "Default", CLR_RESET);
		printf("%soutput_file   : %s%s\n%s", CLR_YELLOW, CLR_GOLD, cmd->output_file ? cmd->output_file : "Default", CLR_RESET);
		for (int i = 0; i < MAX_HEREDOC && cmd->heredoc_delim[i]; i++)
			printf("%sheredoc [% 3d] : %s%s\n%s", CLR_YELLOW, i, CLR_GOLD, cmd->heredoc_delim[i], CLR_RESET);
		printf("%spipe          : %s%d\n%s", CLR_YELLOW, CLR_GOLD, cmd->pipe, CLR_RESET);
		printf("%sappend_mode   : %s%d\n%s", CLR_YELLOW, CLR_GOLD, cmd->append_mode, CLR_RESET);
		printf("%serror_pipe    : %s%d\n%s", CLR_YELLOW, CLR_GOLD, cmd->error_pipe, CLR_RESET);
		printf("%sexit_status   : %s%d\n%s", CLR_YELLOW, CLR_GOLD, cmd->exit_status, CLR_RESET);
		printf("%s===============================%s\n\n", CLR_BLUE, CLR_RESET);

		cmd = cmd->next;
	}
}

void	print_tokens(t_shell *shell)
{
	int		i;
	t_token	*cur;

	cur = shell->tokens;
	i = 0;
	printf("%s====== Liste des t_token ======%s\n", CLR_BLUE, CLR_RESET);
	while (cur)
	{
		printf("%s[%s%d%s] value = \"%s%s%s\" | type = %s", CLR_YELLOW, CLR_GOLD, i, CLR_YELLOW, CLR_GOLD, cur->value, CLR_YELLOW, CLR_RESET);
		if (cur->type == TOK_WORD)
			printf("%sWORD%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_PIPE)
			printf("%sPIPE%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_REDIR_IN)
			printf("%sREDIR_IN%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_REDIR_OUT)
			printf("%sREDIR_OUT%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_APPEND)
			printf("%sAPPEND%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_HEREDOC)
			printf("%sHEREDOC%s", CLR_GOLD, CLR_RESET);
		else if (cur->type == TOK_ERROR)
			printf("%sERROR%s", CLR_RED, CLR_RESET);
		else
			printf("%sUNKNOWN%s", CLR_GOLD, CLR_RESET);
		printf("\n");
		cur = cur->next;
		i++;
	}
	printf("%s================================%s\n\n", CLR_BLUE, CLR_RESET);
}
