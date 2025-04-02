/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_helpers.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 22:17:22 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/22 22:18:26 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_question(t_shell *shell)
{
	int		exit_value;
	char	*res;

	exit_value = shell->exit_status;
	res = ft_itoa(exit_value);
	return (res);
}
