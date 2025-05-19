/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_nquote_dollar.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 19:54:44 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 21:52:28 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static void	write_expanded_or_split(t_shell *shell, char *buffer,
	t_expand *expand, int *empty_buffer, bool in_redir_context)
{
	if (expand->expanded && (in_redir_context || \
			ft_strchr(expand->expanded, ' ') == NULL))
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

void	handle_nquote_dollar(char *buffer, t_shell *shell, t_expand *expand,
	int *empty_buffer, bool in_redir_context)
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
	write_expanded_or_split(shell, buffer, expand, empty_buffer,
		in_redir_context);
	free(expand->expanded);
	shell->i += expand->delta;
}
