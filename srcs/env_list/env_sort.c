/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_sort.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/22 09:21:46 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/24 12:41:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_key2(char *env)
{
	char	*ptr;
	char	*result;
	size_t	len;

	ptr = ft_strchr(env, '=');
	if (!ptr)
		return (ft_strdup(env));
	len = ptr - env;
	result = malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	ft_strncpy(result, env, len);
	result[len] = '\0';
	return (result);
}

static int	should_swap(char *key_j, char *key_i)
{
	if (ft_strcmp(key_j, key_i) > 0)
		return (1);
	return (0);
}

static void	sort_env_util(char **env_array, int j)
{
	char	*temp;

	temp = env_array[j + 1];
	env_array[j + 1] = env_array[j];
	env_array[j] = temp;
}

static void	insertion_shift(char **env_array, int i)
{
	int		j;
	char	*key_i;
	char	*key_j;

	j = i - 1;
	key_i = get_key2(env_array[i]);
	while (j >= 0)
	{
		key_j = get_key2(env_array[j]);
		if (should_swap(key_j, key_i) == 1)
		{
			sort_env_util(env_array, j);
			free(key_j);
			j--;
		}
		else
		{
			free(key_j);
			break ;
		}
	}
	free(key_i);
}

void	sort_env_array(char **env_array)
{
	int		i;

	i = 1;
	while (env_array[i] != NULL)
	{
		insertion_shift(env_array, i);
		i++;
	}
}
