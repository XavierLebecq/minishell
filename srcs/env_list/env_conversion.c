/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_conversion.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 16:47:33 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/22 20:10:00 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_env_list(t_env *env_list)
{
	int	count;

	count = 0;
	while (env_list)
	{
		count++;
		env_list = env_list->next;
	}
	return (count);
}

char	*create_env_entry(t_env *node)
{
	char	*entry;
	size_t	len;

	len = ft_strlen(node->key) + ft_strlen(node->value) + 2;
	entry = malloc(sizeof(char) * len);
	if (!entry)
		return (NULL);
	ft_strlcpy(entry, node->key, ft_strlen(node->key) + 1);
	ft_strlcat(entry, "=", len);
	ft_strlcat(entry, node->value, len);
	return (entry);
}

void	free_partial_env_array(char **env_array, int count)
{
	int	i;

	if (!env_array)
		return ;
	i = 0;
	while (i < count)
	{
		if (env_array[i])
		{
			free(env_array[i]);
			env_array[i] = NULL;
		}
		i++;
	}
	free(env_array);
	env_array = NULL;
}

char	**convert_env_list_to_array(t_env *env_list)
{
	char	**env_array;
	int		size;
	int		i;

	size = count_env_list(env_list);
	env_array = malloc(sizeof(char *) * (size + 1));
	if (!env_array)
		return (NULL);
	i = 0;
	while (env_list)
	{
		env_array[i] = create_env_entry(env_list);
		if (!env_array[i])
		{
			free_partial_env_array(env_array, i);
			return (NULL);
		}
		env_list = env_list->next;
		i++;
	}
	env_array[i] = NULL;
	return (env_array);
}
