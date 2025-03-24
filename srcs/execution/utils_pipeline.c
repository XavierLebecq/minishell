/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_pipeline.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 11:50:07 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 14:28:48 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	get_command_count(t_command	*cmd_list)
{
	int	count;

	count = 0;
	while (cmd_list)
	{
		count++;
		cmd_list = cmd_list->next;
	}
	return (count);
}

void	close_all_pipes(int **pipes, int nb_pipes)
{
	int	i;

	i = 0;
	while (i < nb_pipes)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

void	free_pipes_array(int **pipes, int nb_pipes)
{
	int	i;

	i = 0;
	while (i < nb_pipes)
		free(pipes[i++]);
	free(pipes);
}

int	close_all_pipes_and_free(int **pipes, int nb_pipes)
{
	close_all_pipes(pipes, nb_pipes);
	free_pipes_array(pipes, nb_pipes);
	return (-1);
}
