/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 14:13:35 by xlebecq          ###   ########.fr       */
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

t_command	*parser(t_token *tokens, t_shell *s)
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
		if (!ok)
		{
			s->exit_status = 2;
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

static void	unexpected_paren(const char *input, int *i, t_token **tokens,
	char *buffer)
{
	int	buf_i;

	buf_i = 0;
	if (input[*i] == '(')
	{
		(*i)++;
		lexer_add(tokens, ")", TOK_ERROR);
	}
	else
	{
		buffer[buf_i] = input[*i];
		(*i)++;
		buf_i++;
		buffer[buf_i] = '\0';
		lexer_add(tokens, buffer, TOK_ERROR);
	}
}

static void	unexpected_ampersand_semicolon(const char *line, int *i,
	t_token **tokens, char *buffer)
{
	int		buf_i;
	char	current;
	int		count;

	buf_i = 0;
	current = line[*i];
	count = 0;
	while (line[*i] == current)
	{
		if (count < 2)
		{
			buffer[buf_i] = line[*i];
			buf_i++;
		}
		count++;
		(*i)++;
	}
	buffer[buf_i] = '\0';
	lexer_add(tokens, buffer, TOK_ERROR);
}

void	handle_unexpected_symbols(const char *input, int *i, t_token **tokens)
{
	char	buffer[1024];
	int		buf_i;

	buf_i = 0;
	if (input[*i] == '(' || input[*i] == ')')
	{
		unexpected_paren(input, i, tokens, buffer);
		return ;
	}
	if (input[*i] == '&' || input[*i] == ';')
	{
		unexpected_ampersand_semicolon(input, i, tokens, buffer);
		return ;
	}
	buffer[buf_i] = input[*i];
	(*i)++;
	buf_i++;
	buffer[buf_i] = '\0';
	lexer_add(tokens, buffer, TOK_ERROR);
}

int	handle_input(const char *input, int *i, t_token **tokens)
{
	if (input[*i] == '&' || input[*i] == ';'
		|| input[*i] == '(' || input[*i] == ')')
	{
		handle_unexpected_symbols(input, i, tokens);
		return (1);
	}
	if (input[*i] == '|')
	{
		handle_multi_pipes(input, i, tokens);
		return (1);
	}
	if (input[*i] == '<' || input[*i] == '>')
	{
		handle_multi_redirections(input, i, tokens);
		return (1);
	}
	return (0);
}

void	tokenize(const char *input, int *i, t_token **tokens)
{
	int		handled;
	char	*word;

	if (input[*i] == '#')
	{
		while (input[*i] && input[*i] != '\n')
			(*i)++;
		return ;
	}
	handled = handle_input(input, i, tokens);
	if (handled == 0)
	{
		word = read_word(input, i);
		if (word)
		{
			lexer_add(tokens, word, TOK_WORD);
			free(word);
		}
	}
}
