/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiline_input.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 02:20:43 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/30 00:59:04 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "readline/readline.h"

int	quotes_are_closed(const char *str)
{
	int	i;
	int	single;
	int	dble;

	i = 0;
	single = 0;
	dble = 0;
	while (str[i])
	{
		if (str[i] == '\'' && dble == 0)
			single = !single;
		else if (str[i] == '\"' && single == 0)
			dble = !dble;
		i++;
	}
	if (single == 0 && dble == 0)
		return (1);
	return (0);
}

static char	*join_lines(char *full_input, char *line)
{
	char	*tmp;
	char	*tmp2;

	tmp = NULL;
	tmp2 = NULL;
	tmp = ft_strjoin(full_input, "\n");
	tmp2 = ft_strjoin(tmp, line);
	free(full_input);
	free(tmp);
	return (tmp2);
}

static char	*append_multiline_input_loop(char *full_input)
{
	char	*prompt;
	char	*line;

	prompt = NULL;
	line = NULL;
	if (g_signal == 2 || !quotes_are_closed(full_input))
		prompt = ft_strdup("> ");
	line = readline(prompt);
	if (!line)
	{
		free(prompt);
		return (NULL);
	}
	free(prompt);
	return (line);
}

static char	*append_multiline_input(char *full_input)
{
	char	*line;
	char	*new_full;

	line = NULL;
	new_full = NULL;
	while (!quotes_are_closed(full_input))
	{
		line = append_multiline_input_loop(full_input);
		if (g_signal == 2 || !line)
			break ;
		if (ft_strlen(line) != 0 && *line)
			add_history(line);
		new_full = join_lines(full_input, line);
		free(line);
		full_input = new_full;
	}
	return (full_input);
}

char	*read_multiline_if_needed(char *initial_input)
{
	char	*full_input;

	rl_getc_function = getc;
	signal(SIGINT, &handle_subreadline);
	full_input = NULL;
	full_input = append_multiline_input(initial_input);
	setup_signals();
	return (full_input);
}
