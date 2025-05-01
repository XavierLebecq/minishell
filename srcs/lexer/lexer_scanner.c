/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 23:47:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	read_squoted_part(t_shell *shell, char *buffer, int *j)
{
	shell->i++;
	{
		while (shell->input[shell->i] && shell->input[shell->i] != '\'')
		{
			buffer[*j] = shell->input[shell->i];
			shell->i++;
			(*j)++;
		}
	}
	buffer[*j] = '\0';
	if (shell->input[shell->i] == '\'')
		shell->i++;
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

void	read_nquote_part(char *buffer, int *j, t_shell *shell,
			int *empty_buffer)
{
	int			k;
	int			delta;
	char		*expanded;
	char		*tmp_var;
	char		tmp[2];

	k = 0;
	delta = 0;
	while (shell->input[shell->i] && shell->input[shell->i] != ' ' && \
		shell->input[shell->i] != '"' && shell->input[shell->i] != '\'' && \
		shell->input[shell->i] != '\t' && shell->input[shell->i] != '>' && \
		shell->input[shell->i] != '<')
	{
		if (shell->input[shell->i] == '(' || shell->input[shell->i] == ')')
		{
			if (*j > 0)
			{
				buffer[*j] = '\0';
				lexer_add(shell, buffer, TOK_WORD);
				*j = 0;
				ft_bzero(buffer, TOKEN_BUFFER_SIZE);
			}
			tmp[0] = shell->input[shell->i];
			tmp[1] = '\0';
			lexer_add(shell, tmp, TOK_ERROR);
			shell->i++;
			break ;
		}
		if (shell->input[shell->i] == '\\')
		{
			if (shell->input[shell->i + 1] != '\0')
			{
				buffer[(*j)++] = shell->input[shell->i + 1];
				shell->i += 2;
			}
			else
			{
				shell->i++;
			}
			continue ;
		}
		if (shell->input[shell->i] == '$')
		{
			if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
			{
				if (shell->input[shell->i + 1] != '"' && \
						shell->input[shell->i + 1] != '\'')
					buffer[(*j)++] = '$';
				(shell->i)++;
				continue ;
			}
			if (!shell->input[shell->i + 1])
			{
				buffer[(*j)++] = '$';
				(shell->i)++;
				continue ;
			}
			expanded = expand_one_dollar_var(shell, &shell->input[shell->i]);
			if (shell->input[shell->i + 1] == '?')
				delta = 2;
			else
			{
				tmp_var = get_var_key(&shell->input[shell->i + 1]);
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
			shell->i += delta;
		}
		else
		{
			buffer[(*j)++] = shell->input[shell->i];
			(shell->i)++;
		}
	}
}

void	read_dquoted_part(char *buffer, int *buf_i, t_shell *shell)
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;
	char	*tmp_var;

	k = 0;
	quote = shell->input[shell->i];
	shell->i++;
	delta = 1;
	{
		while (shell->input[shell->i] && shell->input[shell->i] != quote)
		{
			if (shell->input[shell->i] == '\\')
			{
				buffer[(*buf_i)] = shell->input[shell->i + 1];
				(*buf_i)++;
				shell->i += 2;
			}
			if (shell->input[shell->i] == '$')
			{
				if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
				{
					buffer[(*buf_i)++] = '$';
					shell->i++;
					continue ;
				}
				expanded = expand_one_dollar_var(shell,
						&shell->input[shell->i]);
				if (shell->input[shell->i + 1] == '?')
					delta = 2;
				else
				{
					tmp_var = get_var_key(&shell->input[shell->i + 1]);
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
				shell->i += delta;
			}
			else
			{
				buffer[*buf_i] = shell->input[shell->i];
				(*buf_i)++;
				shell->i++;
			}
		}
		buffer[*buf_i] = '\0';
		if (shell->input[shell->i] == quote)
			shell->i++;
	}
}
