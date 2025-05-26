/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 17:17:47 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 17:10:51 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_one_token_part2(t_token **ptmp, t_command **cur, t_shell *s,
	t_command *cmd_list)
{
	if ((*ptmp)->type == TOK_REDIR_OUT
		|| (*ptmp)->type == TOK_APPEND
		|| (*ptmp)->type == TOK_REDIR_IN
		|| (*ptmp)->type == TOK_HEREDOC)
	{
		if (!parse_redirection(*cur, ptmp, s, cmd_list))
			return (0);
		if ((*ptmp)->next)
			*ptmp = (*ptmp)->next;
	}
	return (1);
}

static int	parse_one_token(t_token **ptmp, t_command **cur, t_command *lst,
		t_shell *s)
{
	if ((*ptmp)->type == TOK_ERROR)
		return (parse_error_token((*ptmp), lst, s));
	if ((*ptmp)->type == TOK_WORD)
	{
		add_argument_or_cmd_name(*cur, (*ptmp)->value, s);
		return (1);
	}
	if ((*ptmp)->type == TOK_PIPE)
	{
		if (!parse_pipe(cur, ptmp, s))
			return (0);
		return (1);
	}
	return (parse_one_token_part2(ptmp, cur, s, lst));
}

t_command	*parser(t_shell *shell)
{
	t_command	*cmd_list;
	t_command	*cur;
	t_token		*tmp;
	int			ok;

	cmd_list = init_command();
	cur = cmd_list;
	tmp = shell->tokens;
	while (tmp)
	{
		ok = parse_one_token(&tmp, &cur, cmd_list, shell);
		if (!ok)
		{
			shell->exit_status = 2;
			free_command_list(cmd_list);
			return (NULL);
		}
		tmp = tmp->next;
	}
	if (is_empty_command(cmd_list))
	{
		free_command_list(cmd_list);
		cmd_list = NULL;
	}
	return (cmd_list);
}
