/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/17 10:48:38 by xlebecq          ###   ########.fr       */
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
# include <limits.h>

/*----------------------------------------------------------------------------*/
/*								   STRUCTURES                                 */
/*----------------------------------------------------------------------------*/

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_command
{
	char	*cmd_name;
	char	**args;
	char	*input_file;
	char	*output_file;
	int		pipe;
}	t_command;

typedef struct s_builtin
{
	char	*name;
	void	(*func)(t_command *cmd);
}	t_builtin;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

// Environment list functions

t_env		*env_new_node(const char *key, const char *value);
char		*get_key(const char *env_str);
char		*get_value(const char *env_str);
void		env_add_back(t_env **lst, t_env *new_node);
t_env		*env_init_list(char **envp);
t_env		*create_env_node(char *env_str);
char		**convert_env_list_to_array(t_env *env_list);
char		*get_env_value(t_env *env_list, const char *key);
void		free_env_list(t_env **env);

// Prompt handling functions
int			handle_prompt_iteration(const char *user, t_env *env_list);
int			ft_prompt_loop(t_env *env_list);

// Command execution functions
int			execute_command(t_command *cmd, t_env *env_list);
void		execute_child_process(t_command *cmd, t_env *list);
int			wait_for_child(pid_t pid);

// Utility functions
char		*ft_strjoin(char const *s1, char const *s2);
int			ft_strlen(const char *str);
int			ft_strcmp(const char *s1, const char *s2);
void		ft_putstr_fd(char *s, int fd);
int			ft_isdigit(int c);
char		*ft_strdup(const char *s);
int			is_numeric(const char *str);
long long	ft_atoll(const char *str);
char		*ft_strchr(const char *s, int c);
char		*ft_strncpy(char *dest, const char *src, size_t n);
size_t		ft_strlcat(char *dst, const char *src, size_t dstsize);
size_t		ft_strlcpy(char *dst, const char *src, size_t dstsize);

// File handling functions
int			handle_input_file(const char *input_file);
int			handle_output_file(const char *output_file);

// Built-in command functions
void		ft_pwd(t_command *cmd);
void		ft_exit(t_command *cmd);
void		ft_echo(t_command *cmd);
t_builtin	*get_builtins(void);

// Initialization functions
t_command	init_ls_command(void);

// Cleanup functions
void		free_command(t_command *cmd);

#endif /* MINISHELL_H */
