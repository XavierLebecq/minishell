/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:10:25 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/26 06:38:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"
#include "minishell.h"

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
	if (!is_valid_identifier(arg))
	{
		ft_putstr_fd("minishell: export: '", STDERR_FILENO);
		ft_putstr_fd((char *)arg, STDERR_FILENO);
		ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		*err = 1;
	}
	else if (ft_strnstr(arg, "+=", ft_strlen(arg)))
		handle_export_plus(&shell->env_list, arg);
	else if (ft_strchr(arg, '='))
		update_or_add_env(&shell->env_list, arg);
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
