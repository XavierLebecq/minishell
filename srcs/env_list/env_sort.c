/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 09:21:46 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/22 16:49:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_key2(char *env)
{
	char	*ptr = ft_strchr(env, '=');
	if (!ptr)
		return (ft_strdup(env));
	return (ft_substr(env, 0, ptr - env));
}

void	free_keys(char *key_i, char *key_j)
{
	free(key_i);
	free(key_j);
}

int	should_swap(char *key_j, char *key_i)
{
	return (ft_strcmp(key_j, key_i) > 0);
}

void	sort_env_util(char **env_array, int j)
{
	char	*temp;

	temp = env_array[j + 1];
	env_array[j + 1] = env_array[j];
	env_array[j] = temp;
}

void	sort_env_array(char **env_array)
{
	int		i;
	int		j;
	char	*key_i;
	char	*key_j;

	i = 1;
	while (env_array[i] != NULL)
	{
		key_i = get_key2(env_array[i]);
		j = i - 1;
		while (j >= 0)
		{
			key_j = get_key2(env_array[j]);
			if (should_swap(key_j, key_i))
			{
				sort_env_util(env_array, j);
				j--;
			}
			else
				break;
			free(key_j);
		}
		free(key_i);
		i++;
	}
}
