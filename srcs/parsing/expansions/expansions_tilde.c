/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_tilde.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 22:09:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 14:30:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_tilde(t_shell *shell, const char *arg)
{
	char	*home;
	char	*rest;
	char	*joined;

	if (!arg || arg[0] != '~')
		return (ft_strdup(arg));
	home = get_env_value(shell->env_list, "HOME");
	if (!home)
		return (ft_strdup(arg));
	if (arg[1] == '\0')
		return (ft_strdup(home));
	else if (arg[1] == '/')
	{
		rest = ft_strdup(arg + 1);
		if (!rest)
			return (NULL);
		joined = ft_strjoin(home, rest);
		free(rest);
		return (joined);
	}
	return (ft_strdup(arg));
}
