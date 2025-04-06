//* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_dollars2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+        */
/*   Created: 2025/03/21 00:13:04 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/06 16:12:23 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	expand_append(t_expando *e, const char *str)
{
	size_t	len_str;
	size_t	new_capacity;
	char	*new_buf;

	if (!str)
		return ;
	len_str = ft_strlen(str);
	if (e->j + len_str + 1 >= e->capacity)
	{
		new_capacity = e->capacity;
		while (e->j + len_str + 1 >= new_capacity)
			new_capacity *= 2;
		new_buf = malloc(new_capacity);
		if (!new_buf)
			return ;
		ft_memcpy(new_buf, e->result, e->j);
		free(e->result);
		e->result = new_buf;
		e->capacity = new_capacity;
	}
	ft_memcpy(e->result + e->j, str, len_str);
	e->j += len_str;
	e->result[e->j] = '\0';
}

static void	handle_dollar(t_shell *shell, const char *input, t_expando *e)
{
	char	*expanded;
	int		k;
	char	*tmp_var;

	if (input[e->i + 1]
		&& !ft_isalnum(input[e->i + 1])
		&& input[e->i + 1] != '_'
		&& input[e->i + 1] != '?')
	{
		expand_append(e, "$");
		e->i++;
		return ;
	}
	dprintf(2, "\t%d:%s -> %s\n", __LINE__, __FILE_NAME__, &input[e->i]);
	expanded = expand_one_dollar_var(shell, &input[e->i]);
	dprintf(2, "\t%d:%s -> %s\n", __LINE__, __FILE_NAME__, expanded);
	if (expanded && !strcmp("", expanded))
	{
		dprintf(2, "\t%d:%s\n", __LINE__, __FILE_NAME__);
		expand_append(e, expanded);
		free(expanded);
	}
	k = 1;
	if (input[e->i + 1] == '?')
		k = 2;
	else
	{
		tmp_var = get_var_key(&input[e->i + 1]);
		if (tmp_var)
		{
			k = 1 + (int)ft_strlen(tmp_var);
			free(tmp_var);
		}
	}
	e->i += k;
}

static void	handle_dollar_quote(const char *input, t_expando *e)
{
	char	quote;
	int		start;
	char	*raw;

	quote = input[e->i + 1];
	e->i += 2;
	start = e->i;
	while (input[e->i] && input[e->i] != quote)
		e->i++;
	raw = ft_substr(input, start, e->i - start);
	if (raw)
	{
		expand_append(e, raw);
		free(raw);
	}
	if (input[e->i] == quote)
		e->i++;
}

static void	handle_char(t_shell *shell, const char *input, t_expando *e)
{
	char	tmp[2];

	if (input[e->i] == '\\' && input[e->i + 1] == '$')
	{
		expand_append(e, "$");
		e->i += 2;
	}
	else if (input[e->i] == '$'
		&& (input[e->i + 1] == '"' || input[e->i + 1] == '\''))
	{
		handle_dollar_quote(input, e);
	}
	else if (input[e->i] == '$')
	{
		handle_dollar(shell, input, e);
	}
	else
	{
		tmp[0] = input[e->i];
		tmp[1] = '\0';
		expand_append(e, tmp);
		e->i++;
	}
}

char	*expand_dollars_in_string(t_shell *shell, const char *input)
{
	t_expando	e;

	if (!input)
		return (NULL);
	e.capacity = ft_strlen(input) + 64;
	e.result = malloc(e.capacity);
	if (!e.result)
		return (NULL);
	e.i = 0;
	e.j = 0;
	while (input[e.i])
		handle_char(shell, input, &e);
	e.result[e.j] = '\0';
	return (e.result);
}

static char	*full_expand_arg(t_shell *shell, const char *arg)
{
	char	*tmp;
	char	*final;

	tmp = expand_dollars_in_string(shell, arg);
	if (!tmp)
		return (NULL);
	final = expand_tilde(shell, tmp);
	free(tmp);
	return (final);
}

static void	expand_args(t_shell *shell, char **args)
{
	int		i;
	char	*expanded;

	if (!args)
		return ;
	i = 0;
	while (args[i])
	{
		expanded = full_expand_arg(shell, args[i]);
		if (expanded)
		{
			free(args[i]);
			args[i] = expanded;
		}
		i++;
	}
}

static void	expand_command_name(t_command *cmd, t_shell *shell)
{
	char	*tmp;

	if (!cmd->cmd_name)
		return ;
	tmp = full_expand_arg(shell, cmd->cmd_name);
	free(cmd->cmd_name);
	cmd->cmd_name = tmp;
}

static void	remove_empty_args(t_command *cmd)
{
	char	**new_args;
	int		i;
	int		j;
	int		count_non_empty;

	if (!cmd->args)
		return ;
	count_non_empty = 0;
	i = 0;
	while (cmd->args[i])
	{
		if (cmd->args[i][0] != '\0')
			count_non_empty++;
		i++;
	}
	new_args = malloc(sizeof(char *) * (count_non_empty + 1));
	if (!new_args)
		return ;
	new_args[count_non_empty] = NULL;
	i = 0;
	j = 0;
	while (cmd->args[i])
	{
		if (cmd->args[i][0] != '\0')
		{
			new_args[j] = cmd->args[i];
			j++;
		}
		else
			free(cmd->args[i]);
		i++;
	}
	free(cmd->args);
	cmd->args = new_args;
}

void	expand_all_commands(t_command *cmds, t_shell *shell)
{
	t_command	*curr;

	curr = cmds;
	while (curr)
	{
		expand_command_name(curr, shell);
		expand_args(shell, curr->args);
		remove_empty_args(curr);
		curr = curr->next;
	}
}
