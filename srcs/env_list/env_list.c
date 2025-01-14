/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 11:11:38 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/13 16:19:05 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
		return(NULL);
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
	return ft_strdup(equal_sign + 1);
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

t_env	*env_init_list(char **envp)
{
	t_env	*env_list;
	t_env	*new_node;
	char	*key;
	char	*value;
	int		i;

	env_list = NULL;
	i = 0;
	while (envp[i])
	{
		key = get_key(envp[i]);
		value = get_value(envp[i]);
		new_node = env_new_node(key, value);
		free(key);
		free(value);
		if (!new_node)
			return (env_list);
		env_add_back(&env_list, new_node);
		i++;
	}
	return (env_list);
}

// fonction test
void	print_env_list(t_env *env_list)
{
	while (env_list)
	{
		printf("key: %s\nvalue: %s\n\n", env_list->key, env_list->value);
		env_list = env_list->next;
	}
}
