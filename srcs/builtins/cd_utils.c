/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 13:36:59 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/25 17:28:48 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*check_oldpwd(t_shell *shell)
{
	char	*val;

	val = get_env_value(shell->env_list, "OLDPWD");
	if (!val || !*val)
	{
		ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
		return (NULL);
	}
	return (val);
}

static char	*handle_home_tilde(t_shell *shell, const char *arg)
{
	char	*expanded;

	expanded = expand_tilde(shell, arg);
	if (!expanded || !*expanded || !ft_strcmp(expanded, arg))
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
		free(expanded);
		return (NULL);
	}
	return (expanded);
}

static char	*check_home(t_shell *shell)
{
	char	*val;

	val = NULL;
	val = get_env_value(shell->env_list, "HOME");
	if (!val)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
		return (NULL);
	}
	if (*val == '\0')
		return (ft_strdup("."));
	return (val);
}

char	*get_target_path(t_command *cmd, t_shell *shell)
{
	if (!cmd->args[1] || cmd->args[1][0] == '\0')
		return (check_home(shell));
	else if (!ft_strcmp(cmd->args[1], "-"))
		return (check_oldpwd(shell));
	else if (cmd->args[1][0] == '~')
		return (handle_home_tilde(shell, cmd->args[1]));
	return (cmd->args[1]);
}
