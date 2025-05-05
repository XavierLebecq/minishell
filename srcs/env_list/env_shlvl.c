/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_shlvl.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 13:21:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 14:43:24 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	set_shlvl_value(t_env *node)
{
	int		level;
	char	*new_val;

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

void	adjust_shlvl(t_env *env_list)
{
	t_env	*node;
	t_env	*new_node;

	node = get_env_node(env_list, "SHLVL");
	if (!node)
	{
		new_node = env_list_new_node("SHLVL", "1");
		new_node->exported = 1;
		env_list_add_back(&env_list, new_node);
		return ;
	}
	set_shlvl_value(node);
}
