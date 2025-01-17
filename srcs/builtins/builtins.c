/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 14:25:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/17 10:54:14 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_builtin	*get_builtins(void)
{
	static t_builtin	builtins[] = {
	{"pwd", &ft_pwd},
	{"exit", &ft_exit},
	{"echo", &ft_echo},
	{NULL, NULL}
	};

	return (builtins);
}
