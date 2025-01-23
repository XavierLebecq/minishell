/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 11:11:38 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/22 23:34:32 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_env	*env_init_list(char **envp)
{
	t_env	*env_list;
	t_env	*new_node;
	int		i;

	env_list = NULL;
	i = 0;
	while (envp[i])
	{
		new_node = create_env_node(envp[i]);
		if (!new_node)
		{
			free_env_list(&env_list);
			return (NULL);
		}
		env_add_back(&env_list, new_node);
		i++;
	}
	return (env_list);
}

t_env	*env_new_node(const char *key, const char *value)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	new->key = ft_strdup(key);
	if (!new->key)
	{
		free(new);
		return (NULL);
	}
	new->value = ft_strdup(value);
	if (!new->value)
	{
		free(new->key);
		free(new);
		return (NULL);
	}
	new->next = NULL;
	return (new);
}

void	env_add_back(t_env	**lst, t_env *new_node)
{
	t_env	*tmp;

	if (!lst || !new_node)
		return ;
	if (*lst == NULL)
	{
		*lst = new_node;
		return ;
	}
	tmp = *lst;
	while (tmp->next != NULL)
		tmp = tmp->next;
	tmp->next = new_node;
}

t_env	*create_env_node(char *env_str)
{
	char	*key;
	char	*value;
	t_env	*new_node;

	key = get_key(env_str);
	value = get_value(env_str);
	if (!key || !value)
	{
		free(key);
		free(value);
		return (NULL);
	}
	new_node = env_new_node(key, value);
	free(key);
	free(value);
	return (new_node);
}
