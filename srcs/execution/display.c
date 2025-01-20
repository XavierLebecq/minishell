/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/19 14:20:37 by xlebecq          ###   ########.fr       */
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

	(void)env_list;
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
	simulate_command(input, env_list);
	free(input);
	return (1);
}
