/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 11:11:38 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:08:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*env_list_create_node_from_str(char *env_str)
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
	new_node = env_list_new_node(key, value);
	free(key);
	free(value);
	return (new_node);
}

t_env	*env_list_init(char **envp)
{
	t_env	*env_list;
	t_env	*new_node;
	int		i;

	env_list = NULL;
	i = 0;
	while (envp && envp[i])
	{
		new_node = env_list_create_node_from_str(envp[i]);
		if (!new_node)
		{
			free_env_list(&env_list);
			return (NULL);
		}
		env_list_add_back(&env_list, new_node);
		i++;
	}
	return (env_list);
}

t_env	*env_list_new_node(const char *key, const char *value)
{
	t_env	*new_node;

	new_node = (t_env *)malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	new_node->key = ft_strdup(key);
	if (!new_node->key)
	{
		free(new_node);
		return (NULL);
	}
	new_node->value = ft_strdup(value);
	if (!new_node->value)
	{
		free(new_node->key);
		free(new_node);
		return (NULL);
	}
	new_node->next = NULL;
	return (new_node);
}

void	env_list_add_back(t_env	**lst, t_env *new_node)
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
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
}

void	free_env_list(t_env **env)
{
	t_env	*tmp;
	t_env	*next;

	if (!env || !*env)
		return ;
	tmp = *env;
	while (tmp)
	{
		next = tmp->next;
		free(tmp->key);
		free(tmp->value);
		free(tmp);
		tmp = next;
	}
	*env = NULL;
}
