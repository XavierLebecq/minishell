/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_dollar.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 15:55:58 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 16:10:46 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	is_incomplete_varname(const char *input, t_expando *e)
{
	if (input[e->i + 1]
		&& !ft_isalnum(input[e->i + 1])
		&& input[e->i + 1] != '_'
		&& input[e->i + 1] != '?')
	{
		expand_append(e, "$");
		e->i++;
		return (1);
	}
	return (0);
}

static int	get_dollar_skip_length(const char *input, int i)
{
	char	*tmp_var;
	int		skip;

	skip = 1;
	if (input[i + 1] == '?')
		return (2);
	tmp_var = get_var_key(&input[i + 1]);
	if (tmp_var)
	{
		skip = 1 + (int)ft_strlen(tmp_var);
		free(tmp_var);
	}
	return (skip);
}

static void	expand_dollar_value(t_shell *shell, t_expando *e,
			const char *input)
{
	char	*expanded;

	expanded = expand_one_dollar_var(shell, &input[e->i]);
	if (expanded)
	{
		expand_append(e, expanded);
		free(expanded);
	}
}

void	handle_dollar(t_shell *shell, const char *input, t_expando *e)
{
	int	skip;

	if (is_incomplete_varname(input, e))
		return ;
	expand_dollar_value(shell, e, input);
	skip = get_dollar_skip_length(input, e->i);
	e->i += skip;
}
