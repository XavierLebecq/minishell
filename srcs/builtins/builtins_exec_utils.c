/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_exec_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 07:00:18 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/27 07:09:03 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_child_redirects(t_command *cmd)
{
	if (cmd->input_file)
	{
		if (handle_input_file(cmd->input_file) < 0)
			exit(1);
	}
	if (cmd->output_file)
	{
		if (handle_output_file(cmd->output_file, cmd->append_mode) < 0)
			exit(1);
	}
}
