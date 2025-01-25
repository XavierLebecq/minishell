/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 18:57:10 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// DEBUG rajouter test+=42

static int	is_valid_identifier(const char *str)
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

static void	update_or_add_env(t_env **env_list, const char *arg)
{
	char	*ptr;
	char	*key;
	char	*value;
	int		len;

	ptr = ft_strchr(arg, '=');
	len = ptr - arg;
	key = ft_substr(arg, 0, len);
	value = ft_strdup(ptr + 1);
	if (key && value)
	{
		if (get_env_node(*env_list, key))
			remove_env_var(env_list, key);
		env_list_add_back(env_list, env_list_new_node(key, value));
	}
	free(key);
	free(value);
}

static	void	handle_no_arg(t_command *cmd, t_env **env_list)
{
	char	**env_array;

	env_array = convert_env_list_to_array(*env_list);
	if (!env_array)
	{
		ft_putstr_fd("Error: cant't convert environment.\n", \
		STDERR_FILENO);
		cmd->exit_status = 1;
		return ;
	}
	sort_env_array(env_array);
	print_env_sorted(env_array);
	free_str_array(env_array);
	cmd->exit_status = 0;
}

void	ft_export(t_command *cmd, t_env **env_list)
{
	int	i;
	int	err;

	i = 1;
	err = 0;
	if (!cmd->args[1])
	{
		handle_no_arg(cmd, env_list);
		return ;
	}
	while (cmd->args[i])
	{
		if (!is_valid_identifier(cmd->args[i]))
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(cmd->args[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
			err = 1;
		}
		else if (ft_strchr (cmd->args[i], '='))
			update_or_add_env(env_list, cmd->args[i]);
		i++;
	}
	cmd->exit_status = err;
}
