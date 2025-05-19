/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_word.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 21:46:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 14:45:21 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	fill_buffer(t_shell *shell, char *buffer, int *empty_buffer, \
							t_expand *expand, bool in_redir_context)
{
	expand->expanded = NULL;
	expand->tmp_var = NULL;
	expand->k = 0;
	expand->delta = 0;
	while (shell->input[shell->i]
		&& shell->input[shell->i] != ' ' && shell->input[shell->i] != '\t'
		&& shell->input[shell->i] != '|' && shell->input[shell->i] != '>'
		&& shell->input[shell->i] != '<')
	{
		*empty_buffer |= (shell->input[shell->i] == '\'' || \
			shell->input[shell->i] == '\"');
		if (shell->input[shell->i] == '\'')
			read_squoted_part(shell, buffer);
		else if (shell->input[shell->i] == '\"')
			read_dquoted_part(buffer, shell, expand);
		else
			read_nquote_part(buffer, shell, empty_buffer, expand, in_redir_context);
	}
	buffer[shell->j] = '\0';
	return (1);
}

char	*read_word(t_shell *shell, bool in_redir_context)
{
	char		buffer[TOKEN_BUFFER_SIZE];
	int			empty_buffer;
	char		*word;
	char		*tmp;
	t_expand	expand;

	shell->j = 0;
	empty_buffer = 0;
	ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	fill_buffer(shell, buffer, &empty_buffer, &expand, in_redir_context);
	if (empty_buffer || ft_strlen(buffer) > 0)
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

