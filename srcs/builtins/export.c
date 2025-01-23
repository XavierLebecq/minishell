/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 14:37:29 by xlebecq          ###   ########.fr       */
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

void	update_or_add_env(t_env **env_list, const char *arg)
{
	char	*ptr;
	char	*key;
	char	*value;
	int		len;

	ptr = ft_strchr(arg, '=');
	len = ptr - arg;
	key = ft_substr(arg, 0, len);
	value = ft_strdup(ptr + 1);
	if (get_env_node(*env_list, key))
		remove_env_var(env_list, key);
	env_list_add_back(env_list, env_list_new_node(key, value));
	free(key);
	free(value);
}

static	void	handle_no_arg(t_env **env_list)
{
	char	**env_array;

	env_array = convert_env_list_to_array(*env_list);
	if (!env_array)
	{
		ft_putstr_fd("Erreur de conversion de la liste d'environnement.\n", \
		STDERR_FILENO);
		return ;
	}
	sort_env_array(env_array);
	print_env_sorted(env_array);
	free_env_array(env_array);
}

static void	export_loop(t_command *cmd, t_env **env_list)
{
	int		i;
	int		is_invalid_id;
	char	*found;

	i = 1;
	while (cmd->args[i])
	{
		is_invalid_id = (!is_valid_identifier(cmd->args[i]));
		found = ft_strchr(cmd->args[i], '=');
		if (is_invalid_id)
		{
			ft_putstr_fd("minishell: export: '", STDERR_FILENO);
			ft_putstr_fd(cmd->args[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		}
		else if (found)
			update_or_add_env(env_list, cmd->args[i]);
		i++;
	}
}

void	ft_export(t_command *cmd, t_env **env_list)
{
	int	has_args;

	has_args = (cmd->args[1] != NULL);
	if (!has_args)
	{
		handle_no_arg(env_list);
		return ;
	}
	export_loop(cmd, env_list);
}
