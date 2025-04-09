/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_dollars.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 10:05:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/10 01:41:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	get_var_key_digit(const char *s, char **res)
{
	char	*tmp;

	tmp = NULL;
	tmp = ft_substr(s, 0, 1);
	*res = tmp;
}

static int	get_var_key_loop(const char *str, size_t *i)
{
	while (str[*i]
		&& str[*i] != '='
		&& (ft_isalnum(str[*i]) != 0 || str[*i] == '_'))
	{
		*i = *i + 1;
	}
	return (1);
}

char	*get_var_key(const char *str_after_dollar)
{
	size_t	i;
	char	*varname;

	i = 0;
	varname = NULL;
	if (!str_after_dollar)
		return (NULL);
	if (str_after_dollar[0] == '\0')
		return (NULL);
	if (ft_isdigit(str_after_dollar[0]) != 0)
	{
		get_var_key_digit(str_after_dollar, &varname);
		return (varname);
	}
	get_var_key_loop(str_after_dollar, &i);
	varname = ft_substr(str_after_dollar, 0, i);
	return (varname);
}

static char	*expand_one_dollar_not_question(t_shell *shell, const char *start)
{
	char	*res;
	char	*val;

	res = NULL;
	val = NULL;
	if (!start[1] || start[1] == '\"' || start[1] == '\'' || start[1] == ' ')
	{
		res = ft_strdup("$");
		return (res);
	}
	//printf("Avant -> %s\n", start);
	val = get_var_key(start + 1);
	//printf("Apres -> %s\n", val);
	if (!val)
	{
		res = ft_strdup("$");
		return (res);
	}
	res = get_env_value(shell->env_list, val);
	free(val);
	if (!res)
		return (ft_strdup(""));
	return (ft_strdup(res));
}

char	*expand_one_dollar_var(t_shell *shell, const char *start)
{
	int		cmp;
	char	*res;

	cmp = ft_strncmp(start, "$?", 2);
	res = NULL;
	if (cmp == 0)
	{
		res = expand_question(shell);
		return (res);
	}
	return (expand_one_dollar_not_question(shell, start));
}
