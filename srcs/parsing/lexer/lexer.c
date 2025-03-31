/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 17:41:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
