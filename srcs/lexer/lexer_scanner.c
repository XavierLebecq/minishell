/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 19:37:55 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/07 15:23:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	ft_is_valid_varname(const char *str) {
	size_t	i;

	i = 0;
	while (str[i] != '\0') {
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (false);
		i++;
	}
	return (true);
}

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
		pipeval = ft_strdup("|\n");
	else
		pipeval = ft_strdup("||\n");
	if (!pipeval)
		return ;
	lexer_add(tokens, pipeval, TOK_PIPE);
	free(pipeval);
}

char	*read_word(const char *line, int *i, t_shell *shell)
{
	char	buffer[1024];
	int		j;
	bool	in_squote;
	char	*expanded;
	int		delta;
	int		k;

	j = 0;
	k = 0;
	delta = 1;
	in_squote = false;
	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		if (line[*i] == '\'') {
			in_squote = !in_squote;
			(*i)++;
		}
		else if (in_squote == false && line[*i] == '\"') {
			read_dquoted_part(line, i, buffer, &j, shell);
		}
		else if (in_squote == false && line[*i] == '$') {
			while (line[*i] || line[*i] == ' ')
			{
				if (line[*i] == '$' && ft_is_valid_varname(&line[*i + 1]))
				{
					expanded = expand_one_dollar_var(shell, &line[*i]);
					if (line[*i + 1] == '?')
						delta = 2;
					else
						if (get_var_key(&line[*i + 1]))
							delta = 1 + ft_strlen(get_var_key(&line[*i + 1]));
					if (expanded)
					{
						while (expanded[k])
							buffer[(j)++] = expanded[k++];
						free(expanded);
					}
					(*i) += delta;
				}
				else
				{
					buffer[j] = line[*i];
					(j)++;
					(*i)++;
				}
			}
			buffer[j] = '\0';
		}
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

// tab i / buf_i
void	read_dquoted_part(const char *line, int *i, char *buffer, int *buf_i, t_shell *shell)
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;

	k = 0;
	quote = line[*i];
	(*i)++;
	delta = 1;
	while (line[*i] && line[*i] != quote)
	{
		if (line[*i] == '$')
		{
			expanded = expand_one_dollar_var(shell, &line[*i]);
			if (line[*i + 1] == '?')
				delta = 2;
			else
				if (get_var_key(&line[*i + 1]))
					delta = 1 + ft_strlen(get_var_key(&line[*i + 1]));
			if (expanded)
			{
				while (expanded[k])
					buffer[(*buf_i)++] = expanded[k++];
				free(expanded);
			}
			(*i) += delta;
		}
		else
		{
			buffer[*buf_i] = line[*i];
			(*buf_i)++;
			(*i)++;
		}
	}
	buffer[*buf_i] = '\0';
	if (line[*i] == quote)
		(*i)++;
}

static void	read_dollar_quote_token(const char *line, int *i, t_token **tokens)
{
	char	quote;
	int		start;
	char	*token_value;

	quote = line[*i + 1];
	start = *i;
	*i += 2;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
		(*i)++;
	token_value = ft_substr(line, start, *i - start);
	lexer_add(tokens, token_value, TOK_WORD);
	free(token_value);
}

int	handle_input(const char *input, int *i, t_token **tokens)
{
	if (input[*i] == '$' && (input[*i + 1] == '"' || input[*i + 1] == '\''))
	{
		read_dollar_quote_token(input, i, tokens);
		return (1);
	}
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
