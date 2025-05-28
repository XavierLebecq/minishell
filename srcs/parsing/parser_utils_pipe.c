/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_pipe.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 23:06:57 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/28 19:25:18 by maiboyer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_pipe_error_no_cmd(char *pipeval)
{
	ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
	ft_putstr_fd(pipeval, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
}

static int	handle_pipe_error_next(t_token *next, char *pipeval)
{
	ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
	if (next)
		ft_putstr_fd(next->value, STDERR_FILENO);
	else
		ft_putstr_fd(pipeval, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
	return (0);
}

int	parse_pipe(t_command **cur, t_token **tmp, t_shell *shell)
{
	t_token	*next;
	char	*pipeval;

	(void)shell;
	next = NULL;
	pipeval = (*tmp)->value;
	if (!(*cur)->cmd_name && !(*cur)->input_file && !(*cur)->output_file
		&& !(*cur)->heredoc_delim[0])
	{
		handle_pipe_error_no_cmd(pipeval);
		return (0);
	}
	next = (*tmp)->next;
	(*cur)->pipe = 1;
	if (!next || next->type == TOK_PIPE || next->type == TOK_ERROR)
		return (handle_pipe_error_next(next, pipeval));
	(*cur)->next = init_command();
	(*cur) = (*cur)->next;
	return (1);
}
