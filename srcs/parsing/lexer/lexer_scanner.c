/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 19:37:55 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/23 19:57:10 by xlebecq          ###   ########.fr       */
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
