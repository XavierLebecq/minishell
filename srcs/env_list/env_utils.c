/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 09:26:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/22 09:05:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_key(const char *env_str)
{
	size_t	len;
	char	*key;
	char	*equal_sign;

	equal_sign = strchr(env_str, '=');
	if (!equal_sign)
		return (NULL);
	len = equal_sign - env_str;
	key = malloc(sizeof(char) * (len + 1));
	if (!key)
		return (NULL);
	ft_strncpy(key, env_str, len);
	key[len] = '\0';
	return (key);
}

char	*get_value(const char *env_str)
{
	char	*equal_sign;

	equal_sign = ft_strchr(env_str, '=');
	if (!equal_sign)
		return (NULL);
	return (ft_strdup(equal_sign + 1));
}

t_env	*get_env_node(t_env *env_list, const char *key)
{
	while (env_list)
	{
		if (ft_strcmp(env_list->key, key) == 0)
			return (env_list);
		env_list = env_list->next;
	}
	return (NULL);
}
