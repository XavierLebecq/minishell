/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 22:09:16 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 10:05:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// DEBUG lorsque j efface le dir sur un autre bash et ensuite ls et avec cd
void	ft_pwd(t_command *cmd, t_env **env_list)
{
	char	*cwd;

	(void)env_list;
	(void)cmd;
	cwd = NULL;
	cwd = getcwd(cwd, 0);
	if (cwd)
		printf("%s\n", cwd);
	else
		perror("pwd");
	free(cwd);
}
