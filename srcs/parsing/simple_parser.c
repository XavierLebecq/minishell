/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/27 05:17:46 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_one_token_part2(t_token *tmp, t_command **cur, t_shell *s,
	t_command *cmd_list)
{
	int	ret;

	if (tmp->type == TOK_REDIR_OUT
		|| tmp->type == TOK_APPEND
		|| tmp->type == TOK_REDIR_IN
		|| tmp->type == TOK_HEREDOC)
	{
		ret = parse_redirection(*cur, &tmp, s, cmd_list);
		if (ret == 0)
			return (0);
	}
	return (1);
}

static int	parse_one_token(t_token *tmp, t_command **cur, t_command *lst,
		t_shell *s)
{
	int	ret;

	if (tmp->type == TOK_ERROR)
		return (parse_error_token(tmp, lst, s));
	if (tmp->type == TOK_WORD)
	{
		add_argument_or_cmd_name(*cur, tmp->value, s);
		return (1);
	}
	if (tmp->type == TOK_PIPE)
	{
		ret = parse_pipe(cur, &tmp, s);
		if (ret == 0)
			return (0);
		return (1);
	}
	ret = parse_one_token_part2(tmp, cur, s, lst);
	return (ret);
}

static t_command	*parser(t_token *tokens, t_shell *s)
{
	t_command	*cmd_list;
	t_command	*cur;
	t_token		*tmp;
	int			ok;

	cmd_list = init_command();
	cur = cmd_list;
	tmp = tokens;
	while (tmp)
	{
		ok = parse_one_token(tmp, &cur, cmd_list, s);
		if (ok == 0)
		{
			s->exit_status = 2;
			free_command_list(cmd_list);
			return (NULL);
		}
		tmp = tmp->next;
	}
	if (cmd_list && !cmd_list->cmd_name
		&& !cmd_list->input_file
		&& !cmd_list->output_file
		&& !cmd_list->heredoc_delim
		&& !cmd_list->next)
	{
		free_command_list(cmd_list);
		cmd_list = NULL;
	}
	return (cmd_list);
}

static int	check_line_and_lexer(const char *input, t_shell *shell,
		t_token **tokens)
{
	if (!input)
		return (1);
	if (!*input)
	{
		shell->exit_status = 0;
		return (1);
	}
	*tokens = lexer(input);
	if (!*tokens)
	{
		shell->exit_status = 2;
		return (1);
	}
	return (0);
}

void	simulate_command(const char *input, t_shell *shell)
{
	t_token		*tokens;
	t_command	*cmds;
	int			ret;

	ret = check_line_and_lexer(input, shell, &tokens);
	if (ret != 0)
		return ;
	cmds = parser(tokens, shell);
	free_token_list(&tokens);
	if (!cmds)
		return ;
	apply_pipeline_and_status(cmds, shell);
}
