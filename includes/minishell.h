/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/15 13:12:56 by xlebecq          ###   ########.fr       */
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
# include <limits.h>
# include "libft.h"
# include <stdbool.h>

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
	char				*heredoc_delim;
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
	struct s_token	*next;
}	t_token;

typedef struct s_shell
{
	t_env	*env_list;
	int		exit_status;
	char	*last_input;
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

void		handle_sigint(int sig);
void		handle_sigquit(int sig);
void		setup_signals(void);

int			handle_input(const char *input, int *i, t_token **tokens);
void		handle_unexpected_symbols(const char *input, int *i,
				t_token **tokens);
int			handle_prompt_iteration(const char *user, t_shell *shell);
void		lexer(const char *input, int *i, t_token **tokens, t_shell *shell);
t_command	*parser(t_token *tokens, t_shell *s);
void		handle_unexpected_symbols(const char *input, int *i,
				t_token **tokens);
int			ft_strcmp(const char *s1, const char *s2);
t_env		*env_list_init(char **envp);
void		free_env_list(t_env **env);
void		env_list_add_back(t_env **lst, t_env *new_node);
t_env		*env_list_new_node(const char *key, const char *value);
char		*ft_strncpy(char *dest, const char *src, size_t n);
void		free_partial_env_array(char **env_array, int count);
t_command	*init_command(void);
void		free_token_list(t_token **lst);
int			execute_pipeline(t_command *cmd_list, t_shell *shell, char *input);
void		free_command_list(t_command *lst);
void		lexer_add(t_token **list, const char *str, t_tok_type type);
long long	ft_atoll(const char *str);
int			is_valid_identifier(const char *str);
int			remove_env_var(t_env **env_list, const char *key);
char		*get_env_value(t_env *env_list, const char *key);
char		**convert_env_list_to_array(t_env *env_list);
void		sort_env_array(char **env_array);
void		print_env_sorted(char **sorted_env);
void		free_str_array(char **env_array);
void		handle_export_plus(t_env **env_list, const char *arg);
void		update_or_add_env(t_env **env_list, const char *arg);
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
void		simulate_command(char *input, t_shell *shell);
char		*read_multiline_if_needed(char *inital_input);
int			handle_input_file(const char *input_file);
int			handle_output_file(const char *output_file, int append_mode);
int			try_execute_builtin(t_command *cmd, t_shell *shell);
int			handle_heredoc(const char *delim);
void		execute_child_process(t_command *cmd, t_env *env_list, char *input);
char		*find_executable(t_env *env_list, const char *cmd_name);
void		close_all_pipes(int **pipes, int nb_pipes);
int			close_all_pipes_and_free(int **pipes, int nb_pipes);
int			init_pipes_and_fork(t_command *cmd_list, int **pipes,
				int nb_pipes, t_shell *shell, char *input);
void		free_pipes_array(int **pipes, int nb_pipes);
void		wait_all_children(int nb_cmds, t_command *cmds, t_shell *shell);
int			get_command_count(t_command *cmd_list);
void		ft_colon(t_command *cmd, t_shell *shell);
void		ft_exclamation(t_command *cmd, t_shell *shell);
int			parse_redirection(t_command *cmd, t_token **tmp, t_shell *shell,
				t_command *cmd_list);
int			parse_error_token(t_token *tmp, t_command *cmd_list,
				t_shell *shell);
int			parse_pipe(t_command **cur, t_token **tmp, t_shell *shell);
void		add_argument_or_cmd_name(t_command *cmd, const char *value,
				t_shell *shell);
void		apply_pipeline_and_status(t_command *cmds, t_shell *shell, char *input);
void		expand_all_commands(t_command *cmds, t_shell *shell);
char		*expand_dollars_in_string(t_shell *shell, const char *input);
char		*expand_tilde(t_shell *shell, const char *arg);
char		*expand_question(t_shell *shell);
char		*expand_one_dollar_var(t_shell *shell, const char *start);
char		*get_var_key(const char *str_after_dollar);
int			parse_pipe(t_command **cur, t_token **tmp, t_shell *shell);
void		handle_multi_pipes(const char *line, int *i, t_token **tokens);
void		handle_multi_redirections(const char *input, int *i,
				t_token **tokens);
char		*read_word(const char *line, int *i, t_shell *shell, t_token **tokens);
int			init_pipes(int nb_pipes, int ***pipes);
int			is_valid_number(const char *str);
int			is_out_of_range(const char *str);
int			try_execute_builtin_with_pipeline(t_command *cmd, t_shell *shell);
int			close_all_fd(void);
t_builtin	*get_builtins(void);
int			is_empty_command(t_command *c);
int			init_pipes(int nb_pipes, int ***pipes);
void		close_all_pipes(int **pipes, int nb_pipes);
void		free_pipes_array(int **pipes, int nb_pipes);
int			get_command_count(t_command *cmd_list);
int			execute_command(t_command *cmd, t_shell *shell, char *input);

void		free_token_list(t_token **lst);

void		print_command_list(t_command *cmds);
void		print_tokens(t_token *head);
void		read_dquoted_part(const char *line, int *i, char *buffer,
				int *buf_i, t_shell *shell);
int			export_no_equal(const char *arg, t_shell *shell);
size_t		ft_strslen(char **strs);
void		ft_je_code_sans_chagpt(char *expanded, t_shell *shell, int *i);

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
