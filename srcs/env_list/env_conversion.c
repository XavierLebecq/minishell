/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_conversion.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 16:47:33 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/14 14:32:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	**convert_env_list_to_array(t_env *env_list)
{
	char	**env_array;
	int		size;
	t_env	*tmp;
	int		i;

	size = 0;
	tmp = env_list;
	while (tmp)
	{
		size++;
		tmp = tmp->next;
	}
	env_array = malloc(sizeof(char *)*(size + 1));
	if (!env_array)
		return (NULL);
	i = 0;
	tmp = env_list;
	while (tmp)
	{
		env_array[i] = malloc(ft_strlen(tmp->key) + ft_strlen(tmp->value) + 2);
		if (!env_array[i])
		{
			while (i > 0)
				free(env_array[--i]);
			free(env_array);
			return (NULL);
		}
		ft_strlcpy(env_array[i], tmp->key, ft_strlen(tmp->key) + 1);
		ft_strlcat(env_array[i], "=", ft_strlen(tmp->key) + 2);
		ft_strlcat(env_array[i], tmp->value, ft_strlen(tmp->key) + ft_strlen(tmp->value) + 2);
		i++;
		tmp = tmp->next;
	}
	env_array[i] = NULL;
	return (env_array);
}
	
