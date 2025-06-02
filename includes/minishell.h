/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/06/02 13:32:35 by rparodi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <stdbool.h>
# include <limits.h>
# include "libft.h"

# define MAX_HEREDOC 128

extern volatile sig_atomic_t	g_signal;

typedef struct s_env
{
	char			*key;
	char			*value;
	int				exported;
	struct s_env	*next;
	bool			aff_env;
}	t_env;

typedef struct s_command
{
	char				*cmd_name;
	char				**args;
	char				*input_file;
	char				*output_file;
	int					pipe;
	int					append_mode;
	char				*heredoc_delim[MAX_HEREDOC];
	int					error_pipe;
	struct s_command	*next;
	unsigned char		exit_status;
}	t_command;

typedef enum e_tok_type
{
	TOK_WORD,
	TOK_PIPE,
	TOK_REDIR_IN,
	TOK_REDIR_OUT,
	TOK_APPEND,
	TOK_HEREDOC,
	TOK_EOF,
	TOK_ERROR
}	t_tok_type;

typedef struct s_token
{
	char			*value;
	t_tok_type		type;
	bool			quoted;
	struct s_token	*next;
}	t_token;

typedef struct s_shell
{
	int			i;
	int			j;
	t_token		*tokens;
	t_command	*commands;
	t_env		*env_list;
	int			exit_status;
	char		*input;
	bool		in_redir_context;
}	t_shell;

typedef struct s_builtin
{
	char	*name;
	void	(*func)(t_command *cmd, t_shell *shell);
}	t_builtin;

typedef struct s_expando
{
	char	*result;
	int		i;
	int		j;
	size_t	capacity;
}	t_expando;

typedef struct s_redir
{
	int	stdin;
	int	stdout;
}	t_redir;

typedef struct s_pipe
{
	int	**pipes;
	int	nb_pipes;
	int	index;
}	t_pipe;

typedef struct s_wait_flags
{
	pid_t	last_pid;
	bool	*sigint_occurred;
}	t_wait_flags;

typedef struct s_expand
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;
	char	*tmp_var;
}	t_expand;

typedef struct s_expand_helper
{
	char	**tableau;
	int		x;
}	t_expand_helper;

typedef struct s_env_items
{
	char	*equal_sign;
	char	*key;
	char	*value;
	size_t	len;
	char	bad_char;
}	t_env_items;

bool		ft_is_valid_start_varname(const char *str);
void		handle_subreadline(int sig);
void		handle_sigint(int sig);
void		handle_sigquit(int sig);
void		setup_signals(void);
void		read_nquote_part(char *buffer, t_shell *shell,
				int *empty_buffer, t_expand *expand);
void		exit_m_heredoc(t_shell *shell);
void		read_squoted_part(t_shell *shell, char *buffer);
int			handle_input(const char *input, int *i, t_shell *shell);
int			handle_prompt_iteration(const char *user, t_shell *shell);
void		lexer(t_shell *shell);
t_command	*parser(t_shell *shell);
int			ft_strcmp(const char *s1, const char *s2);
t_env		*env_list_init(char **envp);
void		free_env_list(t_env **env);
void		env_list_add_back(t_env **lst, t_env *new_node);
t_env		*env_list_new_node(const char *key, const char *value);
char		*ft_strncpy(char *dest, const char *src, size_t n);
void		free_partial_env_array(char **env_array, int count);
t_command	*init_command(void);
void		free_token_list(t_shell *shell);
int			execute_pipeline(t_shell *shell);
void		free_command_list(t_command *lst);
void		lexer_add(t_shell *shell, const char *str, t_tok_type type);
long long	ft_atoll(const char *str);
int			is_valid_identifier(const char *str);
int			remove_env_var(t_env **env_list, const char *key);
char		*get_env_value(t_env *env_list, const char *key);
char		**convert_env_list_to_array(t_env *env_list);
void		sort_env_array(char **env_array);
void		print_env_sorted(char **sorted_env);
void		free_str_array(char **env_array);
void		handle_export_plus(t_env **env_list, const char *arg);
void		update_or_add_env(t_env **env_list, const char *arg,
				t_shell *shell);
void		update_or_add_env_plus(t_env **env_list, const char *key,
				const char *to_append);
t_env		*get_env_node(t_env *env_list, const char *key);
void		ft_pwd(t_command *cmd, t_shell *shell);
void		ft_exit(t_command *cmd, t_shell *shell);
void		ft_echo(t_command *cmd, t_shell *shell);
void		ft_unset(t_command *cmd, t_shell *shell);
void		ft_env(t_command *cmd, t_shell *shell);
void		ft_cd(t_command *cmd, t_shell *shell);
void		ft_export(t_command *cmd, t_shell *shell);
void		process_input(t_shell *shell);
char		*read_multiline_if_needed(char *inital_input);
int			handle_input_file(const char *input_file, t_redir *fd);
int			handle_output_file(const char *output_file, int append_mode,
				t_redir *fd);
int			try_execute_builtin(t_command *cmd, t_shell *shell);
int			handle_heredoc(const char *delim, t_redir *fd, t_command *cmd_list,
				t_shell *shell);
void		execute_child_process(t_command *cmd, t_env *env_list,
				t_shell *shell);
char		*find_executable(t_env *env_list, const char *cmd_name);
void		close_all_pipes(int **pipes, int nb_pipes);
int			close_all_pipes_and_free(int **pipes, int nb_pipes);
int			init_pipes_and_fork(int **pipes,
				int nb_pipes, t_shell *shell, pid_t *last_pid);
void		free_pipes_array(int **pipes, int nb_pipes);
void		wait_all_children(int nb_cmds, t_command *cmds, pid_t last_pid);
int			get_command_count(t_command *cmd_list);
void		ft_colon(t_command *cmd, t_shell *shell);
void		ft_exclamation(t_command *cmd, t_shell *shell);
int			parse_redirection(t_command *cmd, t_token **tmp, t_shell *shell);
int			parse_error_token(t_token *tmp, t_shell *shell);
int			parse_pipe(t_command **cur, t_token **tmp);
void		add_argument_or_cmd_name(t_command *cmd, const char *value,
				t_shell *shell);
void		execute(t_shell *shell);
char		*expand_dollars_in_string(t_shell *shell, const char *input);
char		*expand_tilde(t_shell *shell, const char *arg);
char		*expand_question(t_shell *shell);
char		*expand_one_dollar_var(t_shell *shell, const char *start);
char		*get_var_key(const char *str_after_dollar);
void		handle_multi_pipes(const char *line, int *i, t_shell *shell);
void		handle_multi_redirections(const char *input, int *i,
				t_shell *shell);
char		*read_word(t_shell *shell);
int			is_valid_number(const char *str);
int			is_out_of_range(const char *str);
t_builtin	*get_builtins(void);
int			is_empty_command(t_command *c);
int			init_pipes(int nb_pipes, int ***pipes);
int			execute_command(t_shell *shell);
void		print_command_list(t_command *cmds);
void		print_tokens(t_shell *shell);
void		read_dquoted_part(char *buffer, t_shell *shell,
				t_expand *expand);
int			export_no_equal(const char *arg, t_shell *shell);
void		adjust_shlvl(t_env *env_list);
char		*get_target_path(t_command *cmd, t_shell *shell);
int			cd_too_many_args(t_command *cmd);
char		*cd_get_oldpwd(t_shell *shell);
int			cd_execute(t_command *cmd, const char *path, char *oldpwd);
int			change_directory_and_display(t_command *cmd, const char *path);
int			check_first_char(const char *word);
int			parse_redir_assign(t_command *cmd, t_token *tmp, t_token *next,
				t_shell *shell);
int			create_file_if_needed(const char *filename, int append);
void		handle_dollar(t_shell *shell, const char *input, t_expando *e);
void		expand_append(t_expando *e, const char *str);
void		handle_nquote_dollar(char *buffer, t_shell *shell, t_expand *expand,
				int *empty_buffer);
void		handle_leading_space(char *buffer, t_shell *shell,
				t_expand_helper *exp, int *empty_buffer);
void		handle_no_leading_space(char *buffer, t_shell *shell,
				t_expand_helper *exp);
void		handle_middle_and_end(char *buffer, t_shell *shell,
				t_expand_helper *exp, bool is_space_end);
int			is_builtin(char *name);
void		handle_dup_pipes(int **pipes, int nb_pipes, int i, t_command *cmd);
int			setup_redirections(t_command *cmd, t_redir *redir, t_shell *shell);
void		do_execve(char *full_path, t_command *cmd,
				char **env_array, t_env **env_list);
void		handle_stat_fail(char *path, t_command *cmd, t_env **env_list, \
				char **env_array);
void		handle_no_permission(char *path, t_command *cmd, t_env **env_list, \
				char **env_array);
t_token		*get_last_token(t_token *list);
bool		contains_forbidden_chars(const char *value, char *bad_char);
void		print_unexpected_token(t_shell *shell, t_env_items *env);
void		cleanup_child_exit(int exit_code, t_shell *shell);
void		dup2_in_child_single_command(t_redir *redir);
int			open_heredoc_pipe(int *fds);
void		sigint_heredoc(char *line, int *fds);

# define TOKEN_BUFFER_SIZE 4000
# define CLR_RESET "\033[0m"
# define CLR_BLACK "\033[0;30m"
# define CLR_RED "\033[0;31m"
# define CLR_GREEN "\033[0;32m"
# define CLR_YELLOW "\033[0;33m"
# define CLR_BLUE "\033[0;34m"
# define CLR_MAGENTA "\033[0;35m"
# define CLR_CYAN "\033[0;36m"
# define CLR_WHITE "\033[0;37m"
# define CLR_GOLD "\033[38;5;220m"
# define CLR_GREY "\033[38;5;240m"

#endif
