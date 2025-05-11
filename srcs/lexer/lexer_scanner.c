/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/11 09:03:55 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	read_squoted_part(t_shell *shell, char *buffer)
{
	shell->i++;
	{
		while (shell->input[shell->i] && shell->input[shell->i] != '\'')
		{
			buffer[shell->j] = shell->input[shell->i];
			shell->i++;
			shell->j++;
		}
	}
	buffer[shell->j] = '\0';
	if (shell->input[shell->i] == '\'')
		shell->i++;
}

static void	ft_je_code_sans_chatgpt(char *expanded, char *buffer,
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
			shell->j = 0;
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
		shell->j = 0;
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
		shell->j = ft_strlen(buffer);
	}
	x = 0;
	while (tableau[x])
		free(tableau[x++]);
	free(tableau);
	return ;
}

void	read_nquote_part(char *buffer, t_shell *shell,
			int *empty_buffer, t_expand *expand)
{
	char		tmp[2];

	expand->k = 0;
	expand->delta = 0;
	expand->expanded = NULL;
	expand->tmp_var = NULL;
	while (shell->input[shell->i] && shell->input[shell->i] != ' ' && \
		shell->input[shell->i] != '"' && shell->input[shell->i] != '\'' && \
		shell->input[shell->i] != '\t' && shell->input[shell->i] != '>' && \
		shell->input[shell->i] != '<')
	{
		if (shell->input[shell->i] == '(' || shell->input[shell->i] == ')')
		{
			if (shell->j > 0)
			{
				buffer[shell->j] = '\0';
				lexer_add(shell, buffer, TOK_WORD);
				shell->j = 0;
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
				buffer[shell->j++] = shell->input[shell->i + 1];
				shell->i += 2;
			}
			else
				shell->i++;
			continue ;
		}
		if (shell->input[shell->i] == '$')
		{
			if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
			{
				if (shell->input[shell->i + 1] != '"' && \
						shell->input[shell->i + 1] != '\'')
					buffer[shell->j++] = '$';
				(shell->i)++;
				continue ;
			}
			if (!shell->input[shell->i + 1])
			{
				buffer[shell->j++] = '$';
				(shell->i)++;
				continue ;
			}
			expand->expanded = expand_one_dollar_var(shell,
				&shell->input[shell->i]);
			if (shell->input[shell->i + 1] == '?')
				expand->delta = 2;
			else
			{
				expand->tmp_var = get_var_key(&shell->input[shell->i + 1]);
				if (expand->tmp_var)
				{
					expand->delta = 1 + ft_strlen(expand->tmp_var);
					free(expand->tmp_var);
				}
				else
					expand->delta = 1;
			}
			if (expand->expanded && ft_strchr(expand->expanded, ' ') == NULL)
			{
				expand->k = 0;
				while (expand->expanded[expand->k])
					buffer[shell->j++] = expand->expanded[expand->k++];
			}
			else if (expand->expanded)
			{
				ft_je_code_sans_chatgpt(expand->expanded, buffer, shell,
					empty_buffer);
			}
			free(expand->expanded);
			shell->i += expand->delta;
		}
		else
		{
			buffer[shell->j++] = shell->input[shell->i];
			(shell->i)++;
		}
	}
}

void	read_dquoted_part(char *buffer, t_shell *shell, t_expand *expand)
{
	expand->quote = shell->input[shell->i++];
	expand->delta = 1;
	expand->k = 0;
	expand->expanded = NULL;
	expand->tmp_var = NULL;
	while (shell->input[shell->i] && shell->input[shell->i] != expand->quote)
	{
		if (shell->input[shell->i] == '\\')
		{
			buffer[shell->j++] = shell->input[shell->i + 1];
			shell->i += 2;
		}
		if (shell->input[shell->i] == '$')
		{
			if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
			{
				buffer[shell->j++] = '$';
				shell->i++;
				continue ;
			}
			expand->expanded = expand_one_dollar_var(shell, \
				&shell->input[shell->i]);
			if (shell->input[shell->i + 1] == '?')
				expand->delta = 2;
			else
			{
				expand->tmp_var = get_var_key(&shell->input[shell->i + 1]);
				if (expand->tmp_var)
				{
					expand->delta = 1 + ft_strlen(expand->tmp_var);
					free(expand->tmp_var);
				}
				else
					expand->delta = 1;
			}
			if (expand->expanded)
			{
				while (expand->expanded[expand->k])
					buffer[shell->j++] = expand->expanded[expand->k++];
				expand->k = 0;
				free(expand->expanded);
			}
			shell->i += expand->delta;
		}
		else
			buffer[shell->j++] = shell->input[shell->i++];
	}
	buffer[shell->j] = '\0';
	if (shell->input[shell->i] == expand->quote)
		shell->i++;
}
