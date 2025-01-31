/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:36:30 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/31 19:29:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTE_H
# define EXECUTE_H

/*----------------------------------------------------------------------------*/
/*                                INCLUDES                                    */
/*----------------------------------------------------------------------------*/

# include "env.h"

/*----------------------------------------------------------------------------*/
/*                                STRUCTURE                                   */
/*----------------------------------------------------------------------------*/

typedef struct s_pipe_info
{
	int	**pipes;
	int	current_index;
	int	total_pipes;
}	t_pipe_info;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

/* Single command execution */

void	exec_single_no_pipe(t_command *cmd, t_shell *shell);
int		execute_command(t_command *cmd, t_shell *shell);
void	execute_child_process(t_command *cmd, t_env *env_list);
int		wait_for_child(pid_t pid);

/* File redirection handling */

int		handle_input_file(const char *input_file);
int		handle_output_file(const char *output_file);

/* Pipeline Utilities */

int		get_command_count(t_command	*cmd_list);
int		create_pipes(int **pipes, int nb_pipes);
int		init_pipes_and_fork(t_command *cmd_list, int **pipes, int nb_pipes,
			t_shell *shell);
void	close_all_pipes(int **pipes, int nb_pipes);
void	close_unused_pipes(int **pipes, int nb_pipes, int i);
void	free_pipes_array(int **pipes, int nb_pipes);
int		close_all_pipes_and_free(int **pipes, int nb_pipes);
void	wait_all_children(int nb_cmds);

/* Pipeline execution */

int		handle_pipeline_execution(t_command *cmd_list, int **pipes,
			int nb_pipes, t_shell *shell);
void	cleanup_pipes(int **pipes, int nb_pipes, int nb_cmds);
int		init_pipes(int nb_pipes, int ***pipes);
int		execute_pipeline(t_command *cmd_list, t_shell *shell);

/* PATH resolution */

char	*find_executable(t_env *env_list, const char *cmd_name);

#endif
