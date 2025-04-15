/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 22:15:02 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/16 00:12:29 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal = 0;

void	lexer(const char *input, int *i, t_token **tokens, t_shell *shell)
{
	int		handled;
	char	*word;

	if (input[*i] == '#')
	{
		while (input[*i] && input[*i] != '\n')
			(*i)++;
		return ;
	}
	handled = handle_input(input, i, tokens);
	if (handled == 0)
	{
		word = read_word(input, i, shell, tokens);
		if (word)
		{
			printf("word = %s\n", word);
			lexer_add(tokens, word, TOK_WORD);
			free(word);
		}
	}
}

void	simulate_command(char *input, t_shell *shell)
{
	t_token		*tokens;
	t_command	*cmds;
	int			i;

	tokens = NULL;
	i = 0;
	while (input[i])
	{
		while (input[i] == ' ' || input[i] == '\t')
			i++;
		if (!input[i])
			break ;
		lexer(input, &i, &tokens, shell);
	}
	if (!tokens)
		return ;
	cmds = parser(tokens, shell);
	print_tokens(tokens);
	free_token_list(&tokens);
	if (!cmds)
		return ;
	print_command_list(cmds);
	apply_pipeline_and_status(cmds, shell, input);
}

int	handle_prompt_iteration(const char *user, t_shell *shell)
{
	char		*prompt;
	char		*input;

	prompt = ft_strjoin(user, "@minishell> ");
	if (!prompt)
		return (1);
	if (g_signal == 130)
	{
		shell->exit_status = 130;
		g_signal = 0;
	}
	input = readline(prompt);
	free(prompt);
	if (!input)
	{
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		return (0);
	}
	add_history(input);
	input = read_multiline_if_needed(input);
	shell->last_input = input;
	simulate_command(input, shell);
	free(input);
	shell->last_input = NULL;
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
