/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_word.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 21:46:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/01 23:05:51 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*read_word(t_shell *shell)
{
	char	buffer[TOKEN_BUFFER_SIZE];
	int		j;
	int		empty_buffer;
	char	*word;
	char	*tmp;

	j = 0;
	empty_buffer = 0;
	ft_bzero(buffer, TOKEN_BUFFER_SIZE);
	while (shell->input[shell->i]
		&& shell->input[shell->i] != ' ' && shell->input[shell->i] != '\t'
		&& shell->input[shell->i] != '|' && shell->input[shell->i] != '>'
		&& shell->input[shell->i] != '<')
	{
		empty_buffer |= (shell->input[shell->i] == '\'' || shell->input[shell->i] == '\"');
		if (shell->input[shell->i] == '\'')
			read_squoted_part(shell->input, &shell->i, buffer, &j);
		else if (shell->input[shell->i] == '\"')
			read_dquoted_part(shell->input, &shell->i, buffer, &j, shell);
		else
			read_nquote_part(&shell->i, buffer, &j, shell, &empty_buffer);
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
