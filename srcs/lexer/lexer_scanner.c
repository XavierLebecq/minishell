/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 22:44:14 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	read_squoted_part(const char *input, int *i, char *buffer, int *j)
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
				t_shell *shell, int *empty_buffer)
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
			lexer_add(shell, buffer, TOK_WORD);
			*j = 0;
			ft_bzero(buffer, TOKEN_BUFFER_SIZE);
		}
		if (tableau[x])
			lexer_add(shell, tableau[x++], TOK_WORD);
	}
	else if (tableau[x])
	{
		tmp = ft_strjoin(buffer, tableau[x]);
		lexer_add(shell, tmp, TOK_WORD);
		free(tmp);
		*j = 0;
		ft_bzero(buffer, TOKEN_BUFFER_SIZE);
		x++;
	}
	while (tableau[x] && tableau[x + 1])
	{
		lexer_add(shell, tableau[x], TOK_WORD);
		x++;
	}
	if (tableau[x] && is_space_end)
		lexer_add(shell, tableau[x], TOK_WORD);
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

void	read_nquote_part(int *i, char *buffer, int *j,
				t_shell *shell, int *empty_buffer)
{
	int			k;
	int			delta;
	char		*expanded;
	char		*tmp_var;
	char		tmp[2];

	k = 0;
	delta = 0;
	while (shell->input[*i] && shell->input[*i] != ' ' && shell->input[*i] \
		!= '"' && shell->input[*i] != '\'' && shell->input[*i] != '\t' && \
		shell->input[*i] != '>' && shell->input[*i] != '<')
	{
		if (shell->input[*i] == '(' || shell->input[*i] == ')')
		{
			if (*j > 0)
			{
				buffer[*j] = '\0';
				lexer_add(shell, buffer, TOK_WORD);
				*j = 0;
				ft_bzero(buffer, TOKEN_BUFFER_SIZE);
			}
			tmp[0] = shell->input[*i];
			tmp[1] = '\0';
			lexer_add(shell, tmp, TOK_ERROR);
			(*i)++;
			break ;
		}
		if (shell->input[*i] == '\\')
		{
			if (shell->input[*i + 1] != '\0')
			{
				buffer[(*j)++] = shell->input[*i + 1];
				(*i) += 2;
			}
			else
			{
				(*i)++;
			}
			continue ;
		}
		if (shell->input[*i] == '$')
		{
			if (!ft_is_valid_start_varname(&shell->input[*i + 1]))
			{
				if (shell->input[*i + 1] != '"' && shell->input[*i + 1] != '\'')
					buffer[(*j)++] = '$';
				(*i)++;
				continue ;
			}
			if (!shell->input[*i + 1])
			{
				buffer[(*j)++] = '$';
				(*i)++;
				continue ;
			}
			expanded = expand_one_dollar_var(shell, &shell->input[*i]);
			if (shell->input[*i + 1] == '?')
				delta = 2;
			else
			{
				tmp_var = get_var_key(&shell->input[*i + 1]);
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
				ft_je_code_sans_chatgpt(expanded, buffer, j, shell,
					empty_buffer);
			}
			free(expanded);
			(*i) += delta;
		}
		else
		{
			buffer[(*j)++] = shell->input[*i];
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
