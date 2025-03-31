/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_dollars2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 21:49:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/31 16:56:26 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	compute_k(const char *input, t_expando *e)
{
	char	*tmp_key;
	int		k;

	tmp_key = 0;
	k = 1;
	if (input[e->i + 1] == '?')
		k = 2;
	else
	{
		tmp_key = get_var_key(input + e->i + 1);
		if (tmp_key)
		{
			k = 1 + (int)ft_strlen(tmp_key);
			free(tmp_key);
		}
	}
	return (k);
}

static void	handle_dollar(t_shell *shell, const char *input, t_expando *e)
{
	char	*expanded;
	int		k;

	expanded = 0;
	k = 1;
	if (input[e->i + 1] && !ft_isalnum(input[e->i + 1])
		&& input[e->i + 1] != '_' && input[e->i + 1] != '?')
	{
		e->result[e->j++] = '$';
		e->i++;
		return ;
	}
	expanded = expand_one_dollar_var(shell, &input[e->i]);
	ft_memcpy(&e->result[e->j], expanded, ft_strlen(expanded));
	e->j = e->j + (int)ft_strlen(expanded);
	free(expanded);
	k = compute_k(input, e);
	e->i = e->i + k;
}

static void	handle_char(t_shell *shell, const char *input, t_expando *e)
{
	if (input[e->i] == '\\' && input[e->i + 1] == '$')
	{
		e->result[e->j] = '$';
		e->j = e->j + 1;
		e->i = e->i + 2;
	}
	else if (input[e->i] == '$')
		handle_dollar(shell, input, e);
	else
	{
		e->result[e->j] = input[e->i];
		e->j = e->j + 1;
		e->i = e->i + 1;
	}
}

static void	expand_dollars_in_string_loop(t_shell *shell,
	const char *input, t_expando *e)
{
	while (input[e->i])
		handle_char(shell, input, e);
}

char	*expand_dollars_in_string(t_shell *shell, const char *input)
{
	int			len_alloc;
	char		*result;
	t_expando	e;

	if (!input)
		return (0);
	len_alloc = (int)ft_strlen(input);
	len_alloc = len_alloc * 2 + 1;
	result = malloc(sizeof(char) * len_alloc);
	if (!result)
		return (0);
	e.result = result;
	e.i = 0;
	e.j = 0;
	expand_dollars_in_string_loop(shell, input, &e);
	e.result[e.j] = '\0';
	return (result);
}
