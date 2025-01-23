/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/04 22:15:02 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 14:41:01 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	main(int argc, char **argv, char **envp)
{
	t_env	*env_list;

	(void)argc;
	(void)argv;
	env_list = env_list_init(envp);
	if (!env_list)
	{
		perror("env_list_init");
		return (EXIT_FAILURE);
	}
	ft_prompt_loop(env_list);
	free_env_list(&env_list);
	return (EXIT_SUCCESS);
}
