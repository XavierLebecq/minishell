/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 09:37:39 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/31 13:40:27 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	contains_forbidden_chars(const char *value, char *bad_char)
{
	while (*value)
	{
		if (*value == '(' || *value == ')')
		{
			*bad_char = *value;
			return (true);
		}
		value++;
	}
	return (false);
}

void	print_unexpected_token(t_shell *shell, t_env_items *env)
{
	ft_putstr_fd("minishell: syntax error near unexpected token `",
		STDERR_FILENO);
	ft_putchar_fd(env->bad_char, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
<<<<<<< HEAD
	shell->exit_status = 2;
=======
	shell->commands->exit_status = 2;
>>>>>>> temp
	free(env->key);
	free(env->value);
}
