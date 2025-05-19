/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_word.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 21:46:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 21:50:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	fill_buffer(t_shell *shell, char *buffer, int *empty_buffer,
			t_expand *expand, bool in_redir_context)
{
	while (shell->input[shell->i]
		&& shell->input[shell->i] != ' '
		&& shell->input[shell->i] != '\t'
		&& shell->input[shell->i] != '|'
		&& shell->input[shell->i] != '>'
		&& shell->input[shell->i] != '<')
	{
		if (shell->input[shell->i] == '\'')
		{
			*empty_buffer = 1;
			read_squoted_part(shell, buffer);
		}
		else if (shell->input[shell->i] == '\"')
		{
			shell->tokens->quoted = true;
			*empty_buffer = 1;
			read_dquoted_part(buffer, shell, expand);
		}
		else if (shell->input[shell->i] == '\\')
		{
			if (shell->input[shell->i + 1])
			{
				buffer[shell->j++] = shell->input[shell->i + 1];
				shell->i += 2;
			}
			else
				shell->i++;
		}
		else if (shell->input[shell->i] == '$')
		{
			handle_nquote_dollar(buffer, shell, expand, empty_buffer,
				in_redir_context);
		}
		else
		{
			buffer[shell->j++] = shell->input[shell->i];
			shell->i++;
		}
	}
	buffer[shell->j] = '\0';
	return (1);
}

char	*read_word(t_shell *shell, bool in_redir_context)
{
	char		buffer[TOKEN_BUFFER_SIZE];
	int			empty_buffer;
	char		*word;
	t_expand	expand;

	ft_bzero(&expand, sizeof(expand));
	shell->j = 0;
	empty_buffer = 0;
	ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	fill_buffer(shell, buffer, &empty_buffer, &expand,
		in_redir_context);
	if (!empty_buffer && ft_strlen(buffer) == 0)
		return (NULL);
	word = ft_strdup(buffer);
	return (word);
}
