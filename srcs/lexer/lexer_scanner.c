/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 19:37:55 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/04 02:39:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_multi_pipes(const char *line, int *i, t_token **tokens)
{
	int		start;
	int		count;
	char	*pipeval;

	start = *i;
	while (line[*i] == '|')
		(*i)++;
	count = *i - start;
	if (count == 1)
		pipeval = ft_strdup("|");
	else
		pipeval = ft_strdup("||");
	if (!pipeval)
		return ;
	lexer_add(tokens, pipeval, TOK_PIPE);
	free(pipeval);
}

char	*read_word(const char *line, int *i)
{
	char	buffer[1024];
	int		j;

	j = 0;
	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		if (line[*i] == '\'' || line[*i] == '\"')
			read_quoted_part(line, i, buffer, &j);
		else
		{
			buffer[j] = line[*i];
			j++;
			(*i)++;
		}
	}
	buffer[j] = '\0';
	return (ft_strdup(buffer));
}

void	read_quoted_part(const char *line, int *i, char *buffer, int *buf_i)
{
	char	quote;

	quote = line[*i];
	(*i)++;
	while (line[*i] && line[*i] != quote)
	{
		buffer[*buf_i] = line[*i];
		(*buf_i)++;
		(*i)++;
	}
	if (line[*i] == quote)
		(*i)++;
}

/*
** handle_unexpected_symbols() et handle_multi_redirections() restent inchangés
** ...
*/

static void	read_dollar_quote_token(const char *line, int *i, t_token **tokens)
{
	/*
	** On détecte $' ou $" :
	** on va lire TOUT le bloc $"..."
	** (ou $'...') jusqu'à la quote fermante, sans casser la structure.
	** Ainsi, on crée un SEUL token qui contient par ex: $"HOME"
	*/
	char	quote;
	int		start;
	char	*token_value;

	quote = line[*i + 1];    // c’est soit '"' soit '\''
	start = *i;
	*i += 2;                 // on saute $ et " (ou ')
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
		(*i)++;             // on saute la quote fermante
	// maintenant, on a le token complet, ex: $"HOME"
	token_value = ft_substr(line, start, *i - start);
	lexer_add(tokens, token_value, TOK_WORD);
	free(token_value);
}

int	handle_input(const char *input, int *i, t_token **tokens)
{
	/*
	** 1) On intercepte le cas $"
	**    (ou $') pour le transformer en token unique : $"HOME" par ex.
	*/
	if (input[*i] == '$' && (input[*i + 1] == '"' || input[*i + 1] == '\''))
	{
		read_dollar_quote_token(input, i, tokens);
		return (1);
	}

	/* Ensuite, comme avant : */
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

