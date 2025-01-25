/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 22:15:02 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/24 22:09:05 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_sigint(int sig)
{
	(void)sig;
	ft_putstr_fd("\n", STDOUT_FILENO);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

static void	handle_sigquit(int sig)
{
	(void)sig;
	rl_on_new_line();
	rl_redisplay();
}

static void	setup_signals(void)
{
	signal(SIGINT, &handle_sigint);
	signal(SIGQUIT, &handle_sigquit);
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
	if (!shell.env_list)
	{
		perror("env_list_init");
		return (EXIT_FAILURE);
	}
	ft_prompt_loop(&shell);
	free_env_list(&shell.env_list);
	rl_clear_history();
	return (EXIT_SUCCESS);
}
