/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/28 10:05:16 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "builtins.h"

static t_command	*parse_input_line(const char *input, int *count)
{
	char		**p;
	t_command	*res;

	p = ft_split(input, '|');
	if (!p)
		return (NULL);
	res = build_command_list(p, count);
	free_str_array(p);
	return (res);
}

static void	parse_and_execute(const char *input, t_shell *shell)
{
	t_command	*lst;
	int			n;

	n = 0;
	lst = parse_input_line(input, &n);
	if (!lst)
	{
		ft_putstr_fd("error parsing input.\n", STDERR_FILENO);
		shell->exit_status = 2;
		return ;
	}
	if (n == 1)
	{
		if (!try_execute_builtin(lst, shell))
			execute_command(lst, shell);
		shell->exit_status = lst->exit_status;
	}
	else
		execute_pipeline(lst, shell);
	free_command_list(lst);
}

static int	is_line_all_spaces(const char *input)
{
	int	i;

	i = 0;
	while (input[i])
	{
		if (input[i] != ' ' && input[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

void	simulate_command(const char *input, t_shell *shell)
{
	if (!input || !*input || is_line_all_spaces(input))
	{
		shell->exit_status = 0;
		return ;
	}
	parse_and_execute(input, shell);
}
