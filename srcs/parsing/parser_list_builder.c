/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_list_builder.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 15:11:52 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/27 23:42:02 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	parse_token_loop(t_command *cmd, char **tok, int *j)
{
	int	i;

	i = 0;
	while (tok[i])
	{
		if (!ft_strcmp(tok[i], ">"))
		{
			if (handle_redir_out(cmd, tok, &i, 0))
				return (1);
		}
		else if (!ft_strcmp(tok[i], ">>"))
		{
			if (handle_redir_out(cmd, tok, &i, 1))
				return (1);
		}
		else if (!ft_strcmp(tok[i], "<"))
		{
			if (handle_redir_in(cmd, tok, &i, 0))
				return (1);
		}
		else if (!ft_strcmp(tok[i], "<<"))
		{
			if (handle_redir_in(cmd, tok, &i, 1))
				return (1);
		}
		else
		{
			cmd->args[*j] = ft_strdup(tok[i]);
			if (!cmd->args[*j])
				return (1);
			(*j)++;
			i++;
		}
	}
	return (0);
}

static t_command	*parse_command_segment(const char *seg)
{
	char		**tok;
	t_command	*cmd;
	int			j;

	tok = ft_split(seg, ' ');
	if (!tok)
		return (NULL);
	cmd = ft_calloc(1, sizeof(t_command));
	if (!cmd)
	{
		free_str_array(tok);
		return (NULL);
	}
	cmd->args = ft_calloc(ft_strlen(seg) + 1, sizeof(char *));
	if (!cmd->args)
	{
		free_str_array(tok);
		free(cmd);
		return (NULL);
	}
	j = 0;
	if (parse_token_loop(cmd, tok, &j))
		ft_putstr_fd("minishell: parse error in tokens\n", STDERR_FILENO);
	cmd->args[j] = NULL;
	if (cmd->args[0])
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
