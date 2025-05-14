/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/14 01:16:16 by xlebecq          ###   ########.fr       */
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

static void	handle_leading_space(char *buffer, t_shell *shell,
	t_expand_helper *exp, int *empty_buffer)
{
	if (ft_strlen(buffer) || *empty_buffer)
	{
		*empty_buffer = false;
		lexer_add(shell, buffer, TOK_WORD);
		shell->j = 0;
		ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	}
	if (exp->tableau[exp->x])
		lexer_add(shell, exp->tableau[exp->x++], TOK_WORD);
}

static void	handle_no_leading_space(char *buffer, t_shell *shell,
		t_expand_helper *exp)
{
	char	*tmp;

	if (exp->tableau[exp->x])
	{
		tmp = ft_strjoin(buffer, exp->tableau[exp->x]);
		lexer_add(shell, tmp, TOK_WORD);
		free(tmp);
		shell->j = 0;
		ft_bzero(buffer, TOKEN_BUFFER_SIZE);
		exp->x++;
	}
}

static void	handle_middle_and_end(char *buffer, t_shell *shell,
		t_expand_helper *exp, bool is_space_end)
{
	while (exp->tableau[exp->x] && exp->tableau[exp->x + 1])
	{
		lexer_add(shell, exp->tableau[exp->x], TOK_WORD);
		exp->x++;
	}
	if (exp->tableau[exp->x] && is_space_end)
		lexer_add(shell, exp->tableau[exp->x], TOK_WORD);
	else if (exp->tableau[exp->x])
	{
		ft_strlcpy(buffer, exp->tableau[exp->x], TOKEN_BUFFER_SIZE);
		shell->j = ft_strlen(buffer);
	}
}

static void	ft_je_code_sans_chatgpt(char *expanded, char *buffer,
	t_shell *shell, int *empty_buffer)
{
	t_expand_helper	exp;
	bool			is_space_start;
	bool			is_space_end;

	is_space_start = expanded[0] == ' ';
	is_space_end = expanded[ft_strlen(expanded) - 1] == ' ';
	exp.tableau = ft_split(expanded, ' ');
	exp.x = 0;
	if (is_space_start)
		handle_leading_space(buffer, shell, &exp, empty_buffer);
	else
		handle_no_leading_space(buffer, shell, &exp);
	handle_middle_and_end(buffer, shell, &exp, is_space_end);
	free_str_array(exp.tableau);
	return ;
}

static bool	handle_parens(t_shell *shell, char *buffer)
{
	char	tmp[2];

	if (!ft_strchr("()", shell->input[shell->i]))
		return (false);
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
	return (true);
}

static bool	handle_backslash(t_shell *shell, char *buffer)
{
	if (shell->input[shell->i + 1])
	{
		buffer[shell->j++] = shell->input[shell->i + 1];
		shell->i += 2;
	}
	else
		shell->i++;
	return (true);
}

static void	set_expand_delta(t_shell *shell, t_expand *expand)
{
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
}

static void	write_expanded_or_split(t_shell *shell, char *buffer,
	t_expand *expand, int *empty_buffer)
{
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
}

static void	handle_nquote_dollar(char *buffer, t_shell *shell, t_expand *expand,
	int *empty_buffer)
{
	if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
	{
		if (shell->input[shell->i + 1] != '"' && \
				shell->input[shell->i + 1] != '\'')
			buffer[shell->j++] = '$';
		(shell->i)++;
		return ;
	}
	if (!shell->input[shell->i + 1])
	{
		buffer[shell->j++] = '$';
		(shell->i)++;
		return ;
	}
	set_expand_delta(shell, expand);
	write_expanded_or_split(shell, buffer, expand, empty_buffer);
	free(expand->expanded);
	shell->i += expand->delta;
}

void	read_nquote_part(char *buffer, t_shell *shell,
			int *empty_buffer, t_expand *expand)
{
	expand->k = 0;
	expand->delta = 0;
	expand->expanded = NULL;
	expand->tmp_var = NULL;
	while (shell->input[shell->i] && !ft_strchr(" |\t><'\"",
			shell->input[shell->i]))
	{
		if (handle_parens(shell, buffer))
			break ;
		else if (shell->input[shell->i] == '\\')
		{
			handle_backslash(shell, buffer);
			continue ;
		}
		if (shell->input[shell->i] == '$')
		{
			handle_nquote_dollar(buffer, shell, expand, empty_buffer);
			continue ;
		}
		else
		{
			buffer[shell->j++] = shell->input[shell->i];
			(shell->i)++;
		}
	}
}

static void	set_expand_dquoted(t_shell *shell, t_expand *expand)
{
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
}

static void	write_expanded_to_buffer(char *buffer, t_shell *shell,
		t_expand *expand)
{
	if (expand->expanded)
	{
		while (expand->expanded[expand->k])
			buffer[shell->j++] = expand->expanded[expand->k++];
		expand->k = 0;
		free(expand->expanded);
	}
}

static bool	handle_dquote_dollar(char *buffer, t_shell *shell, t_expand *expand)
{
	if (!ft_is_valid_start_varname(&shell->input[shell->i + 1]))
	{
		buffer[shell->j++] = '$';
		shell->i++;
		return (true);
	}
	set_expand_dquoted(shell, expand);
	write_expanded_to_buffer(buffer, shell, expand);
	shell->i += expand->delta;
	return (false);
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
			if (handle_dquote_dollar(buffer, shell, expand))
				continue ;
		}
		else
			buffer[shell->j++] = shell->input[shell->i++];
	}
	buffer[shell->j] = '\0';
	if (shell->input[shell->i] == expand->quote)
		shell->i++;
}
