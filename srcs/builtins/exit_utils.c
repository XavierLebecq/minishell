/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:50:23 by xlebecq           #+#    #+#             */
/*   Updated: 2025/06/02 13:32:22 by rparodi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	exit_m_heredoc(t_shell *shell)
{
	if (g_signal == 2)
		cleanup_child_exit(130, shell);
	else
		cleanup_child_exit(1, shell);
}

int	is_valid_number(const char *str)
{
	int	i;

	i = 0;
	if (!str[i])
		return (0);
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i])
	{
		if (!ft_isdigit((unsigned char)str[i]))
			return (0);
		i++;
	}
	return (1);
}

int	is_out_of_range(const char *str)
{
	int		len;
	bool	is_negative;

	is_negative = false;
	len = ft_strlen(str);
	if (str[0] == '+' || str[0] == '-')
		len--;
	if (str[0] == '-')
		is_negative = true;
	if (len > 19)
		return (1);
	if (is_negative == false && ft_strcmp("9223372036854775807", str) < 0)
		return (1);
	if (is_negative == true && ft_strcmp("-9223372036854775808", str) < 0)
		return (1);
	return (0);
}
