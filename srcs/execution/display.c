/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/06 11:10:31 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Displays the minishell prompt */

int	handle_prompt_iteration(const char *user, char **envp)
{
	char		*prompt;
	char		*input;
	t_command	cmd;

	char	*args[] = {"/bin/ls", "-l", NULL};

	cmd.cmd_name = "/bin/ls";
	cmd.args = args;
	cmd.input_file = NULL;
	cmd.output_file = NULL;
	cmd.input_file = NULL;
	cmd.pipe = 0;
	prompt = ft_strjoin(user, "@minishell> ");
	if (!prompt)
	{
		perror("malloc");
		return (1);
	}
	input = readline(prompt);
	free(prompt);
	if (!input)
	{
		printf("exit\n");
		return (0);
	}
	if (*input)
		add_history(input);
	if (ft_strcmp(input, "ls -l") == 0)
		execute_command(&cmd, envp);
	free(input);
	return (1);
}

int	ft_prompt_loop(char **envp)
{
	const char	*user = getenv("USER");

	if (!user)
		user = "unknow";
	while (1)
	{
		if (!handle_prompt_iteration(user, envp))
			break ;
	}
	rl_clear_history();
	return (0);
}
