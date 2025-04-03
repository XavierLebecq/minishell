/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_print.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 10:58:44 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/03 16:59:06 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parse_env_entry(const char *env, char **key, char **value)
{
	char	*equal_sign;
	size_t	key_len;

	equal_sign = ft_strchr(env, '=');
	if (equal_sign)
	{
		key_len = equal_sign - env;
		*key = ft_substr(env, 0, key_len);
		if (!*key)
			return (-1);
		*value = ft_strdup(equal_sign + 1);
		if (!*value)
		{
			free(*key);
			return (-1);
		}
	}
	else
	{
		*key = ft_strdup(env);
		if (!*key)
			return (-1);
		*value = NULL;
	}
	return (0);
}

void	print_declare_x(const char *key, const char *value)
{
	ft_putstr_fd("declare -x ", STDOUT_FILENO);
	ft_putstr_fd((char *)key, STDOUT_FILENO);
	if (value)
	{
		ft_putstr_fd("=\"", STDOUT_FILENO);
		ft_putstr_fd((char *)value, STDOUT_FILENO);
		ft_putstr_fd("\"", STDOUT_FILENO);
	}
	ft_putstr_fd("\n", STDOUT_FILENO);
}

static void	ft_print_env_entry(const char *env, t_shell *shell)
{
	char	*key;
	char	*value;

	if (parse_env_entry(env, &key, &value) == -1)
		return ;
	print_declare_x(key, value, shell);
	free(key);
	if (value)
		free(value);
}

void	print_env_sorted(char **sorted_env, t_shell *shell)
{
	int	i;

	i = 0;
	while (sorted_env[i])
	{
		ft_print_env_entry(sorted_env[i], shell);
		i++;
	}
}
