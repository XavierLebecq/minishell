/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/25 01:23:52 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	read_input_and_check(t_shell *shell, char *prompt, char **input)
{
	(void)shell;
	*input = readline(prompt);
	free(prompt);
	if (!*input)
	{
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		return (0);
	}
	if (**input)
		add_history(*input);
	return (1);
}

static int	handle_prompt_iteration(const char *user, t_shell *shell)
{
	char		*prompt;
	char		*input;
	int			ret;

	prompt = NULL;
	input = NULL;
	ret = 0;
	prompt = ft_strjoin(user, "@minishell> ");
	if (!prompt)
	{
		perror("malloc");
		return (1);
	}
	ret = read_input_and_check(shell, prompt, &input);
	if (ret == 0)
	{
		if (input)
			free(input);
		return (0);
	}
	input = read_multiline_if_needed(input);
	shell->last_input = input;
	simulate_command(input, shell);
	free(input);
	shell->last_input = NULL;
	return (1);
}

int	ft_prompt_loop(t_shell *shell)
{
	const char	*user;
	int			ret_value;

	user = NULL;
	ret_value = 0;
	user = get_env_value(shell->env_list, "USER");
	if (!user)
		user = "unknown";
	while (1)
	{
		ret_value = handle_prompt_iteration(user, shell);
		if (!ret_value)
			break ;
	}
	return (0);
}
