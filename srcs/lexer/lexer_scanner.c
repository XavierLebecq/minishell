/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/17 15:25:48 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/23 14:19:37 by xlebecq          ###   ########.fr       */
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
