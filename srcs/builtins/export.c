/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/25 17:21:26 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	export_equal(const char *arg, t_shell *shell)
{
	t_env	*existing;

	existing = NULL;
	remove_env_var(&shell->env_list, arg);
	update_or_add_env(&shell->env_list, arg, shell);
	existing = get_env_node(shell->env_list, arg);
	if (existing)
		existing->exported = 1;
}

int	export_no_equal(const char *arg, t_shell *shell)
{
	t_env	*existing;
	t_env	*newv;

	existing = get_env_node(shell->env_list, arg);
	if (existing)
		existing->exported = 1;
	else
	{
		newv = env_list_new_node(arg, NULL);
		if (newv)
			newv->exported = 1;
		newv->aff_env = false;
		env_list_add_back(&shell->env_list, newv);
	}
	return (1);
}

static	void	handle_no_arg(t_command *cmd, t_shell *shell)
{
	char	**env_array;

	env_array = convert_env_list_to_array(shell->env_list);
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

static void	process_export_arg(const char *arg, t_shell *shell, int *err)
{
	char	*str_found;

	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd("minishell: export: '", STDERR_FILENO);
		str_found = (char *)arg;
		ft_putstr_fd(str_found, STDERR_FILENO);
		ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		*err = 1;
		return ;
	}
	str_found = ft_strnstr(arg, "+=", ft_strlen(arg));
	if (str_found)
	{
		handle_export_plus(&shell->env_list, arg);
		return ;
	}
	str_found = ft_strchr(arg, '=');
	if (str_found)
	{
		export_equal(arg, shell);
		return ;
	}
	export_no_equal(arg, shell);
}

void	ft_export(t_command *cmd, t_shell *shell)
{
	int		i;
	int		err;

	i = 1;
	err = 0;
	if (!cmd->args[1])
	{
		handle_no_arg(cmd, shell);
		return ;
	}
	while (cmd->args[i])
	{
		process_export_arg(cmd->args[i], shell, &err);
		i++;
	}
	cmd->exit_status = err;
}
