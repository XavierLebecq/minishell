/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/04 02:42:32 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** On retire la définition de 'handle_input' d’ici, pour éviter la double définition.
** Il n'y a plus que 'handle_unexpected_symbols()' et d'autres petites fonctions
** qu'on conserve.
*/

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

