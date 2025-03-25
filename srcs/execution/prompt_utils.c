/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 03:36:16 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/25 04:01:10 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	read_input_and_check(t_shell *shell, char *prompt, char **input)
{
	char	*local_input;

	(void)shell;
	local_input = readline(prompt);
	free(prompt);
	if (local_input == NULL)
	{
		ft_putstr_fd("exit\n", STDOUT_FILENO);
		return (0);
	}
	if (*local_input != '\0')
		add_history(local_input);
	*input = local_input;
	return (1);
}

int	handle_prompt_iteration(const char *user, t_shell *shell)
{
	char		*prompt;
	char		*input;
	int			ret;

	prompt = ft_strjoin(user, "@minishell> ");
	if (!prompt)
	{
		perror("malloc");
		return (1);
	}
	input = NULL;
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
