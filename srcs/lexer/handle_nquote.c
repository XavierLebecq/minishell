/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_nquote.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 20:04:55 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/14 20:06:00 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_leading_space(char *buffer, t_shell *shell,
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

void	handle_no_leading_space(char *buffer, t_shell *shell,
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

void	handle_middle_and_end(char *buffer, t_shell *shell,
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
