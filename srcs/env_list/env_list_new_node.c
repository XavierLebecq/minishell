/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list_new_node.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 15:06:13 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 15:14:56 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_env	*allocate_new_node(void)
{
	t_env	*node;

	node = (t_env *)malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = NULL;
	node->value = NULL;
	node->exported = 0;
	node->next = NULL;
	node->aff_env = true;
	return (node);
}

static int	set_key_value(t_env *node, const char *key, const char *value)
{
	node->key = ft_strdup(key);
	if (!node->key)
	{
		free(node);
		return (0);
	}
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
		{
			free(node->key);
			free(node);
			return (0);
		}
	}
	return (1);
}

t_env	*env_list_new_node(const char *key, const char *value)
{
	t_env	*new_node;

	new_node = allocate_new_node();
	if (!new_node)
		return (NULL);
	if (!set_key_value(new_node, key, value))
		return (NULL);
	return (new_node);
}
