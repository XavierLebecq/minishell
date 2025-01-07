/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/07 19:02:17 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/*----------------------------------------------------------------------------*/
/*                                 INCLUDES                                   */
/*----------------------------------------------------------------------------*/

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>

/*----------------------------------------------------------------------------*/
/*								   STRUCTURES                                 */
/*----------------------------------------------------------------------------*/

typedef struct s_command
{
	char	*cmd_name;
	char	**args;
	char	*input_file;
	char	*output_file;
	int		pipe;
}	t_command;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

int			handle_prompt_iteration(const char *user, char **envp);
int			ft_prompt_loop(char **envp);
int			execute_command(t_command *cmd, char **envp);
char		*ft_strjoin(char const *s1, char const *s2);
int			ft_strlen(const char *str);
int			ft_strcmp(const char *s1, const char *s2);
int			handle_input_file(const char *input_file);
int			handle_output_file(const char *output_file);
void		execute_child_process(t_command *cmd, char **envp);
int			wait_for_child(pid_t pid);
t_command	init_ls_command(void);
char		*ft_strdup(const char *s);
void		free_command(t_command *cmd);
void		pwd(void);

#endif
