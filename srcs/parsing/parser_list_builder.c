/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_list_builder.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 15:11:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/31 12:29:17 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_command	*create_cmd_tokens(char ***tok, const char *seg)
{
	t_command	*cmd;

	*tok = ft_split(seg, ' ');
	if (!*tok)
		return (NULL);
	cmd = ft_calloc(1, sizeof(t_command));
	if (!cmd)
	{
		free_str_array(*tok);
		return (NULL);
	}
	cmd->args = ft_calloc(ft_strlen(seg) + 1, sizeof(char *));
	if (!cmd->args)
	{
		free_str_array(*tok);
		free(cmd);
		return (NULL);
	}
	return (cmd);
}

static t_command	*parse_command_segment(const char *seg)
{
	char		**tok;
	t_command	*cmd;
	int			j;

	cmd = create_cmd_tokens(&tok, seg);
	if (!cmd)
		return (NULL);
	j = 0;
	if (parse_token_loop(cmd, tok, &j))
		ft_putstr_fd("minishell: parse error in tokens\n", STDERR_FILENO);
	cmd->cmd_name = ft_strdup(cmd->args[0]);
	free_str_array(tok);
	return (cmd);
}

static t_command	*parse_and_link_segment(char *seg,
		t_command **prev, t_command **head, int *count)
{
	char		*trim;
	t_command	*node;

	trim = ft_strtrim(seg, "\t");
	if (!trim)
		return (NULL);
	node = parse_command_segment(trim);
	free(trim);
	if (!node)
		return (NULL);
	if (!*head)
		*head = node;
	else
		(*prev)->next = node;
	*prev = node;
	(*count)++;
	return (node);
}

t_command	*build_command_list(char **seg, int *count)
{
	t_command	*head;
	t_command	*prev;
	t_command	*node;
	int			i;

	i = 0;
	head = NULL;
	prev = NULL;
	while (seg[i])
	{
		node = parse_and_link_segment(seg[i], &prev, &head, count);
		if (!node)
			return (head);
		i++;
	}
	return (head);
}
