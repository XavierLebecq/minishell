/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils3.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/05 14:53:01 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/05 14:53:42 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_first_char(const char *word)
{
	int	i;

	i = 0;
	if (!word)
		return (0);
	if (!word[i])
		return (0);
	if (!ft_isalpha(word[i]) && word[i] != '_')
		return (0);
	return (1);
}
