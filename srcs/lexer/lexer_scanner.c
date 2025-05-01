/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 04:53:02 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"

#define TOKEN_BUFFER_SIZE 1024

void	handle_multi_pipes(const char *line, int *i, t_token **tokens)
{
	int		start;
	int		count;

	start = *i;
	while (line[*i] == '|')
		(*i)++;
	count = *i - start;
	if (count == 1)
		lexer_add(tokens, "|", TOK_PIPE);
	else
		lexer_add(tokens, "||", TOK_PIPE);
}

static bool	ft_is_valid_start_varname(const char *str)
{
	size_t	i;

	i = 0;
	if (!ft_isalnum(str[i]) && str[i] != '_' && (str[i] != '?'
			&& str[i] != '$'))
		return (false);
	i++;
	return (true);
}

static void	read_squoted_part(const char *input, int *i, char *buffer, int *j)
{
	(*i)++;
	{
		while (input[*i] && input[*i] != '\'')
		{
			buffer[*j] = input[*i];
			(*i)++;
			(*j)++;
		}
	}
	buffer[*j] = '\0';
	if (input[*i] == '\'')
		(*i)++;
}

static void	ft_je_code_sans_chatgpt(char *expanded, char *buffer, int *j,
				t_token **tokens, int *empty_buffer)
{
	char	**tableau;
	char	*tmp;
	int		x;
	bool	is_space_start;
	bool	is_space_end;

	is_space_start = expanded[0] == ' ';
	is_space_end = expanded[ft_strlen(expanded) - 1] == ' ';
	tableau = ft_split(expanded, ' ');
	x = 0;
	if (is_space_start)
	{
		if (ft_strlen(buffer) || *empty_buffer)
		{
			*empty_buffer = false;
			lexer_add(tokens, buffer, TOK_WORD);
			*j = 0;
			ft_bzero(buffer, TOKEN_BUFFER_SIZE);
		}
		if (tableau[x])
			lexer_add(tokens, tableau[x++], TOK_WORD);
	}
	else if (tableau[x])
	{
		tmp = ft_strjoin(buffer, tableau[x]);
		lexer_add(tokens, tmp, TOK_WORD);
		free(tmp);
		*j = 0;
		ft_bzero(buffer, TOKEN_BUFFER_SIZE);
		x++;
	}
	while (tableau[x] && tableau[x + 1])
	{
		lexer_add(tokens, tableau[x], TOK_WORD);
		x++;
	}
	if (tableau[x] && is_space_end)
		lexer_add(tokens, tableau[x], TOK_WORD);
	else if (tableau[x])
	{
		ft_strlcpy(buffer, tableau[x], TOKEN_BUFFER_SIZE);
		*j = ft_strlen(buffer);
	}
	x = 0;
	while (tableau[x])
		free(tableau[x++]);
	free(tableau);
	return ;
}

static void	read_nquote_part(const char *line, int *i, char *buffer, int *j,
				t_shell *shell, t_token **tokens, int *empty_buffer)
{
	int		k;
	int		delta;
	char	*expanded;
	char	*tmp_var;

	k = 0;
	delta = 0;
	while (line[*i] && line[*i] != ' ' && line[*i] != '"' && line[*i] != '\''
		&& line[*i] != '\t' && line[*i] != '>' && line[*i] != '<')
	{
		if (line[*i] == '(' || line[*i] == ')')
		{
			if (*j > 0)
			{
				buffer[*j] = '\0';
				lexer_add(tokens, buffer, TOK_WORD);
				*j = 0;
				ft_bzero(buffer, TOKEN_BUFFER_SIZE);
			}
			{
				char	tmp[2] = { line[*i], '\0' };
				lexer_add(tokens, tmp, TOK_ERROR);
			}
			(*i)++;
			break ;
		}
		if (line[*i] == '\\')
		{
			if (line[*i + 1] != '\0')
			{
				buffer[(*j)++] = line[*i + 1];
				(*i) += 2;
			}
			else
			{
				(*i)++;
			}
			continue ;
		}
		if (line[*i] == '$')
		{
			if (!ft_is_valid_start_varname(&line[*i + 1]))
			{
				if (line[*i + 1] != '"' && line[*i + 1] != '\'')
					buffer[(*j)++] = '$';
				(*i)++;
				continue ;
			}
			if (!line[*i + 1])
			{
				buffer[(*j)++] = '$';
				(*i)++;
				continue ;
			}
			expanded = expand_one_dollar_var(shell, &line[*i]);
			if (line[*i + 1] == '?')
				delta = 2;
			else
			{
				tmp_var = get_var_key(&line[*i + 1]);
				if (tmp_var)
				{
					delta = 1 + ft_strlen(tmp_var);
					free(tmp_var);
				}
				else
					delta = 1;
			}
			if (expanded && ft_strchr(expanded, ' ') == NULL)
			{
				k = 0;
				while (expanded[k])
					buffer[(*j)++] = expanded[k++];
			}
			else if (expanded)
			{
				ft_je_code_sans_chatgpt(expanded, buffer, j, tokens,
					empty_buffer);
			}
			free(expanded);
			(*i) += delta;
		}
		else
		{
			buffer[(*j)++] = line[*i];
			(*i)++;
		}
	}
}

void	read_dquoted_part(const char *line, int *i, char *buffer, int *buf_i,
			t_shell *shell)
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;
	char	*tmp_var;

	k = 0;
	quote = line[*i];
	(*i)++;
	delta = 1;
	{
		while (line[*i] && line[*i] != quote)
		{
			if (line[*i] == '\\')
			{
				buffer[(*buf_i)] = line[*i + 1];
				(*buf_i)++;
				(*i) += 2;
			}
			if (line[*i] == '$')
			{
				if (!ft_is_valid_start_varname(&line[*i + 1]))
				{
					buffer[(*buf_i)++] = '$';
					(*i)++;
					continue ;
				}
				expanded = expand_one_dollar_var(shell, &line[*i]);
				if (line[*i + 1] == '?')
					delta = 2;
				else
				{
					tmp_var = get_var_key(&line[*i + 1]);
					if (tmp_var)
					{
						delta = 1 + ft_strlen(tmp_var);
						free(tmp_var);
					}
					else
						delta = 1;
				}
				if (expanded)
				{
					while (expanded[k])
						buffer[(*buf_i)++] = expanded[k++];
					k = 0;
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
}

char	*read_word(const char *line, int *i, t_shell *shell, t_token **tokens)
{
	char	buffer[TOKEN_BUFFER_SIZE];
	int		j;
	int		empty_buffer;
	char	*word;
	char	*tmp;

	j = 0;
	empty_buffer = 0;
	ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		empty_buffer |= (line[*i] == '\'' || line[*i] == '\"');
		if (line[*i] == '\'')
			read_squoted_part(line, i, buffer, &j);
		else if (line[*i] == '\"')
			read_dquoted_part(line, i, buffer, &j, shell);
		else
			read_nquote_part(line, i, buffer, &j, shell, tokens, &empty_buffer);
	}
	buffer[j] = '\0';
	if (empty_buffer || ft_strlen(buffer) >= 0)
	{
		word = ft_strdup(buffer);
		if (!word)
			return (NULL);
		if (word[0] == '~')
		{
			tmp = expand_tilde(shell, word);
			free(word);
			return (tmp);
		}
		return (word);
	}
	return (NULL);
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
