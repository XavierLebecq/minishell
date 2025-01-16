/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/16 09:29:39 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Displays the minishell prompt */

int	ft_prompt_loop(t_env *env_list)
{
	const char	*user;

	user = get_env_value(env_list, "USER");
	if (!user)
		user = "unknow";
	while (1)
	{
		if (!handle_prompt_iteration(user, env_list))
			break ;
	}
	rl_clear_history();
	return (0);
}

int	handle_prompt_iteration(const char *user, t_env *env_list)
{
	char		*prompt;
	char		*input;
	t_command	cmd;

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
	cmd = init_ls_command();
	if (ft_strcmp(input, "ls -l") == 0)
		execute_command(&cmd, env_list);
	free_command(&cmd);
	free(input);
	return (1);
}

t_command	init_ls_command(void)
{
	t_command	cmd;
	char		**args;

	args = malloc(3 * sizeof(char *));
	args[0] = ft_strdup("/bin/ls");
	args[1] = ft_strdup("-l");
	args[2] = NULL;
	cmd.cmd_name = args[0];
	cmd.args = args;
	cmd.input_file = NULL;
	cmd.output_file = NULL;
	cmd.pipe = 0;
	return (cmd);
}

void	free_command(t_command *cmd)
{
	if (cmd->args)
	{
		free(cmd->args[0]);
		free(cmd->args[1]);
		free(cmd->args);
	}
}
