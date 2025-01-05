/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/05 22:30:05 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Displays the minishell prompt */

int	handle_prompt_iteration(const char *user)
{
	char	*prompt;
	char	*input;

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
	free(input);
	return (1);
}

int	ft_prompt_loop(void)
{
	const char	*user = getenv("USER");

	if (!user)
		user = "unknow";
	while (1)
	{
		if (!handle_prompt_iteration(user))
			break ;
	}
	rl_clear_history();
	return (0);
}
