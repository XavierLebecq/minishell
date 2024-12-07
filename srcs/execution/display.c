/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   display.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/06 03:18:35 by xlebecq           #+#    #+#             */
/*   Updated: 2024/12/07 01:03:05 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Displays the minishell prompt */

int	ft_display_prompt(void)
{
	char	*input;
	char	*prompt;
	char	*user;

	user = getenv("USER");
	if (!user)
		user = "unknow";

	while (1)
	{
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
			break ;
		}
		if (*input)
			add_history(input);
		free(input);
	}
	return (0);
}
