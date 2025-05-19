/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 22:15:02 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 15:02:25 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*get_last_token(t_token *list)
{
	t_token	*tmp;

	tmp = list;
	if (!tmp)
		return (NULL);
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}

volatile sig_atomic_t	g_signal = 0;

void	lexer(t_shell *shell)
{
	int		handled;
	char	*word;
	t_token	*last;
	bool	in_redir_context;

	if (shell->input[shell->i] == '#')
	{
		while (shell->input[shell->i] && shell->input[shell->i] != '\n')
			shell->i++;
		return ;
	}
	handled = handle_input(shell->input, &shell->i, shell);
	if (handled == 0)
	{
		in_redir_context = false;
		last = get_last_token(shell->tokens);
		if (last && (last->type == TOK_REDIR_IN || last->type == TOK_REDIR_OUT
				|| last->type == TOK_APPEND || last->type == TOK_HEREDOC))
			in_redir_context = true;
		word = read_word(shell, in_redir_context);
		if (word)
		{
			lexer_add(shell, word, TOK_WORD);
			free(word);
		}
	}
}

void	process_input(t_shell *shell)
{
	shell->tokens = NULL;
	shell->i = 0;
	while (shell->input[shell->i])
	{
		while (shell->input[shell->i] == ' ' || shell->input[shell->i] == '\t')
			shell->i++;
		if (!shell->input[shell->i])
			break ;
		lexer(shell);
	}
	if (!shell->tokens)
		return ;
	shell->commands = parser(shell);
	if (!shell->commands)
	{
		free_token_list(shell);
		shell->tokens = NULL;
		return ;
	}
	//print_tokens(shell);
	free_token_list(shell);
	//print_command_list(shell->commands);
	execute(shell);
}

int	handle_prompt_iteration(const char *user, t_shell *shell)
{
	char		*prompt;

	prompt = ft_strjoin(user, "@minishell> ");
	if (!prompt)
		return (1);
	shell->input = readline(prompt);
	free(prompt);
	if (!shell->input)
	{
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		return (0);
	}
	if (g_signal == 130)
	{
		shell->exit_status = 130;
		g_signal = 0;
	}
	add_history(shell->input);
	shell->input = read_multiline_if_needed(shell->input);
	process_input(shell);
	free(shell->input);
	shell->input = NULL;
	return (1);
}

static int	ft_prompt_loop(t_shell *shell)
{
	const char	*user;

	user = get_env_value(shell->env_list, "USER");
	if (!user)
		user = "unknown";
	while (1)
	{
		if (!handle_prompt_iteration(user, shell))
			break ;
	}
	return (0);
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argv;
	if (argc > 1 && ft_strcmp(argv[1], "--help") == 0)
	{
		ft_putstr_fd("usage: ./minishell (no argumends needed)\n", \
				STDOUT_FILENO);
		return (EXIT_SUCCESS);
	}
	setup_signals();
	shell.exit_status = 0;
	shell.env_list = env_list_init(envp);
	ft_prompt_loop(&shell);
	free_env_list(&shell.env_list);
	rl_clear_history();
	close_all_fd();
	return (EXIT_SUCCESS);
}
