/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dup2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 23:03:33 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/28 23:06:34 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	dup2_in_child_single_command(t_redir *redir)
{
	if (redir->stdin != -1)
	{
		dup2(redir->stdin, STDIN_FILENO);
		close(redir->stdin);
	}
	if (redir->stdout != -1)
	{
		dup2(redir->stdout, STDOUT_FILENO);
		close(redir->stdout);
	}
}
