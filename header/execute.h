/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:36:30 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/17 16:48:33 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTE_H
# define EXECUTE_H

# include "env.h"

// Command execution functions
int		execute_command(t_command *cmd, t_env *env_list);
void	execute_child_process(t_command *cmd, t_env *env_list);
int		wait_for_child(pid_t pid);

// File handling functions
int		handle_input_file(const char *input_file);
int		handle_output_file(const char *output_file);

#endif
