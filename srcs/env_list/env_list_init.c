/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 11:11:38 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/30 20:14:38 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	init_minimal_env_posix(t_env **env_list)
{
	char	cwd[PATH_MAX];
	t_env	*node;

	if (!env_list)
		return ;
	if (getcwd(cwd, sizeof(cwd)))
	{
		node = env_list_new_node("PWD", cwd);
		node->exported = 1;
		env_list_add_back(env_list, node);
	}
	node = env_list_new_node("SHLVL", "1");
	node->exported = 1;
	env_list_add_back(env_list, node);
	node = env_list_new_node("PATH", "/user/local/bin:/usr/bin:/bin");
	node->exported = 1;
	env_list_add_back(env_list, node);
}

static t_env	*env_list_create_node_from_str(char *env_str)
{
	char	*equal_sign;
	size_t	len;
	char	*key;
	char	*value;
	t_env	*new_node;

	equal_sign = ft_strchr(env_str, '=');
	if (!equal_sign)
		return (NULL);
	len = equal_sign - env_str;
	key = malloc(sizeof(char) * (len + 1));
	if (!key)
		return (NULL);
	ft_strncpy(key, env_str, len);
	key[len] = '\0';
	value = ft_strdup(equal_sign + 1);
	if (!value)
		return (free(key), NULL);
	new_node = env_list_new_node(key, value);
	if (new_node)
		new_node->exported = 1;
	new_node->aff_env = true;
	return (free(key), free(value), new_node);
}

static void	adjust_shlvl(t_env *env_list)
{
	t_env	*node;
	int		level;
	char	*new_val;
	t_env	*new_node;

	node = get_env_node(env_list, "SHLVL");
	if (!node)
	{
		new_node = env_list_new_node("SHLVL", "1");
		new_node->exported = 1;
		env_list_add_back(&env_list, new_node);
		return ;
	}
	if (!node->value)
	{
		node->value = ft_strdup("1");
		return ;
	}
	level = ft_atoi(node->value);
	level++;
	if (level < 0)
		level = 0;
	else if (level > 999)
		level = 1;
	new_val = ft_itoa(level);
	free(node->value);
	node->value = new_val;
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
	if (!env_list)
		init_minimal_env_posix(&env_list);
	adjust_shlvl(env_list);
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
	if (value != NULL)
	{
		new_node->value = ft_strdup(value);
		if (!new_node->value)
		{
			free(new_node->key);
			free(new_node);
			return (NULL);
		}
	}
	else
		new_node->value = NULL;
	new_node->exported = 0;
	new_node->next = NULL;
	new_node->aff_env = true;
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
