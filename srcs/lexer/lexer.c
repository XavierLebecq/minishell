/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 21:54:12 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	unexpected_paren(const char *input, int *i, t_shell *shell,
	char *buffer)
{
	int	buf_i;

	buf_i = 0;
	if (input[*i] == '(')
	{
		(*i)++;
		lexer_add(shell, ")", TOK_ERROR);
	}
	else
	{
		buffer[buf_i] = input[*i];
		(*i)++;
		buf_i++;
		buffer[buf_i] = '\0';
		lexer_add(shell, buffer, TOK_ERROR);
	}
}

static void	unexpected_ampersand_semicolon(const char *line, int *i,
	t_shell *shell, char *buffer)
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
	lexer_add(shell, buffer, TOK_ERROR);
}

static void	handle_unexpected_symbols(const char *input, int *i, t_shell *shell)
{
	char	buffer[1024];
	int		buf_i;

	buf_i = 0;
	if (input[*i] == '(' || input[*i] == ')')
	{
		unexpected_paren(input, i, shell, buffer);
		return ;
	}
	if (input[*i] == '&' || input[*i] == ';')
	{
		unexpected_ampersand_semicolon(input, i, shell, buffer);
		return ;
	}
	buffer[buf_i] = input[*i];
	(*i)++;
	buf_i++;
	buffer[buf_i] = '\0';
	lexer_add(shell, buffer, TOK_ERROR);
}

void	handle_multi_pipes(const char *line, int *i, t_shell *shell)
{
	int		start;
	int		count;

	start = *i;
	while (line[*i] == '|')
		(*i)++;
	count = *i - start;
	if (count == 1)
		lexer_add(shell, "|", TOK_PIPE);
	else
		lexer_add(shell, "||", TOK_PIPE);
}

int	handle_input(const char *input, int *i, t_shell *shell)
{
	if (input[*i] == '&' || input[*i] == ';'
		|| input[*i] == '(' || input[*i] == ')')
	{
		handle_unexpected_symbols(input, i, shell);
		return (1);
	}
	if (input[*i] == '|')
	{
		handle_multi_pipes(input, i, shell);
		return (1);
	}
	if (input[*i] == '<' || input[*i] == '>')
	{
		handle_multi_redirections(input, i, shell);
		return (1);
	}
	return (0);
}
