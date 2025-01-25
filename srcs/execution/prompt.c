/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/25 19:03:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Displays the minishell prompt */

static int	handle_prompt_iteration(const char *user, t_shell *shell)
{
	char		*prompt;
	char		*input;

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
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		return (0);
	}
	if (*input)
		add_history(input);
	simulate_command(input, shell);
	free(input);
	return (1);
}

int	ft_prompt_loop(t_shell *shell)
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
