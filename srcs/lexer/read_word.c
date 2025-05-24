/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_word.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 21:46:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/24 15:14:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	condition_ok(t_shell *shell)
{
	if (shell->input[shell->i]
		&& shell->input[shell->i] != ' '
		&& shell->input[shell->i] != '\t'
		&& shell->input[shell->i] != '|'
		&& shell->input[shell->i] != '>'
		&& shell->input[shell->i] != '<')
		return (1);
	return (0);
}

static void	handle_backslash(t_shell *shell, char *buffer)
{
	if (shell->input[shell->i + 1])
	{
		buffer[shell->j++] = shell->input[shell->i + 1];
		shell->i += 2;
	}
	else
		shell->i++;
}

static int	fill_buffer(t_shell *shell, char *buffer, int *empty_buffer,
			t_expand *expand)
{
	while (condition_ok(shell))
	{
		if (shell->input[shell->i] == '\'')
		{
			*empty_buffer = 1;
			read_squoted_part(shell, buffer);
		}
		else if (shell->input[shell->i] == '\"')
		{
			if (shell->tokens)
				shell->tokens->quoted = true;
			*empty_buffer = 1;
			read_dquoted_part(buffer, shell, expand);
		}
		else if (shell->input[shell->i] == '\\')
			handle_backslash(shell, buffer);
		else if (shell->input[shell->i] == '$')
			handle_nquote_dollar(buffer, shell, expand, empty_buffer);
		else
			buffer[shell->j++] = shell->input[shell->i++];
	}
	buffer[shell->j] = '\0';
	return (1);
}

char	*read_word(t_shell *shell)
{
	char		buffer[TOKEN_BUFFER_SIZE];
	int			empty_buffer;
	char		*word;
	t_expand	expand;
	char		*tmp;

	ft_bzero(&expand, sizeof(expand));
	shell->j = 0;
	empty_buffer = 0;
	ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	fill_buffer(shell, buffer, &empty_buffer, &expand);
	if (!empty_buffer && ft_strlen(buffer) == 0)
		return (NULL);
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
