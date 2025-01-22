/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:36:30 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/20 19:23:22 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTE_H
# define EXECUTE_H

# include "env.h"

typedef struct s_pipe_info
{
	int	**pipes;
	int	current_index;
	int	total_pipes;
}	t_pipe_info;

// Command execution functions
int		execute_command(t_command *cmd, t_env *env_list);
void	execute_child_process(t_command *cmd, t_env *env_list);
int		wait_for_child(pid_t pid);

// File handling functions
int		handle_input_file(const char *input_file);
int		handle_output_file(const char *output_file);

void	close_all_pipes(int **pipes, int nb_pipes);
int		get_command_count(t_command	*cmd_list);
void	free_pipes_array(int **pipes, int nb_pipes);
void	close_unused_pipes(int **pipes, int nb_pipes, int i);
int		close_all_pipes_and_free(int **pipes, int nb_pipes);

void	exec_child(t_command *cmd, t_pipe_info *pipe_info, t_env *env_list);
int		create_pipes(int **pipes, int nb_pipes);
int		init_pipes_and_fork(t_command *cmd_list, \
int **pipes, int nb_pipes, t_env *env_list);
int		execute_pipeline(t_command *cmd_list, t_env *env_list);
void	wait_all_children(int nb_cmds);
char	*find_executable(t_env *env_list, const char *cmd_name);
int		init_pipes(int nb_pipes, int ***pipes);
int		handle_pipeline_exexcution(t_command *cmd_list, int **pipes, \
int nb_pipes, t_env *env_list);
void	cleanup_pipes(int **pipes, int nb_pipes, int nb_cmds);

#endif
