/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 00:41:19 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/27 21:51:47 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	skip_comment(const char *line, int *i)
{

	while (line[*i] && line[*i] != '\n')
		(*i)++;
}

static void	skip_spaces(const char *line, int *i)
{
	while (line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
}

static int	handle_line_char(const char *line, int *i, t_token **tokens)
{
	if (line[*i] == '&' || line[*i] == ';'
		|| line[*i] == '(' || line[*i] == ')')
	{
		handle_unexpected_symbols(line, i, tokens);
		return (1);
	}
	if (line[*i] == '|')
	{
		handle_multi_pipes(line, i, tokens);
		return (1);
	}
	if (line[*i] == '<' || line[*i] == '>')
	{
		handle_multi_redirections(line, i, tokens);
		return (1);
	}
	return (0);
}

static void	tokenize_char_or_word(const char *line, int *i, t_token **tokens)
{
	int		handled;
	char	*word;

	if (line[*i] == '#')
	{
		skip_comment(line, i);
		return;
	}
	handled = handle_line_char(line, i, tokens);
	if (handled == 0)
	{
		word = read_word(line, i);
		if (word)
		{
			lexer_add(tokens, word, TOK_WORD);
			free(word);
		}
	}
}

static void	tokenize_line(const char *line, t_token **tokens)
{
	int	i;

	i = 0;
	while (line[i])
	{
		skip_spaces(line, &i);
		if (!line[i])
			break ;
		tokenize_char_or_word(line, &i, tokens);
	}
}

t_token	*lexer(const char *line)
{
	t_token	*tokens;

	tokens = NULL;
	if (!line || !*line)
		return (NULL);
	tokenize_line(line, &tokens);
	return (tokens);
}
