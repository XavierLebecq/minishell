/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/21 17:15:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	print_env_sorted(t_env *env_list)
{
	char	**sorted_env;
	int		i;

	i = 0;
	sorted_env = convert_env_list_to_array(env_list);
	sort_env_array(sorted_env);
	while (sorted_env[i])
	{
		ft_putstr_fd("declare -x ", STDOUT_FILENO);
		ft_putstr_fd(sorted_env[i]->key, STDOUT_FILENO);
		if (sorted_env[i]->value)
		{
			ft_putstr_fd("=\"", STDOUT_FILENO);
			ft_putstr_fd(sorted_env[i]->value, STDOUT_FILENO);
			ft_putstr_fd("\"", STDOUT_FILENO);
		}
		ft_putstr_fd("\n", STDOUT_FILENO);
		i++;
	}
	free_env_array(sorted_env);
}

int	is_valid_identifier(const char *str)
{
	int	i;

	i = 0;

	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	update_or_add_env(t_env **env_list, const char *arg)
{
	char	*key;
	char	*value;

	key = ft_substr(arg, 0, ft_strchr(arg, '=') - arg);
	value = ft_strdup(ft_strchr(arg, '=') + 1);
	if (get_env_node(*env_list, key))
		remove_env_var(env_list, key);
	env_add_back(env_list, env_new_node(key, value));
	free(key);
	free(value);
}

void	ft_export(t_command *cmd, t_env **env_list)
{
	int	i;

	i = 1;
	if (!cmd->args[1])
	{
		print_env_sorted(*env_list);
		return;
	}
	while (cmd->args[i])
	{
		if (!is_valid_identifier(cmd->args[i]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(cmd->args[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		}
		else if (ft_strchr(cmd->args[i], '='))
			update_or_add_env(env_list, cmd->args[i]);
		i++;
	}
}
