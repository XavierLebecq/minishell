/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 21:24:34 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/08 10:25:25 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	check_first_char(const char *word)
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

static int	is_key_value_assignment(const char *word)
{
	int	i;
	int	check;

	check = check_first_char(word);
	if (check == 0)
		return (0);
	i = 1;
	while (word[i] && word[i] != '=')
	{
		if (!ft_isalnum(word[i]) && word[i] != '_')
			return (0);
		i++;
	}
	if (word[i] == '=')
	{
		if (i > 0)
			return (1);
	}
	return (0);
}



static void	update_or_add_local_var(t_env **env_list, const char *arg)
{
	char	*equal_sign;
	char	*key;
	char	*value;
	size_t	len;
	t_env	*newv;

	equal_sign = ft_strchr(arg, '=');
	if (!equal_sign)
		return;
	len = equal_sign - arg;
	key = ft_substr(arg, 0, len);
	value = ft_strdup(equal_sign + 1);
	if (!key || !value)
		return ((void)(free(key), free(value)));
	remove_env_var(env_list, key);
	newv = env_list_new_node(key, value);
	if (newv)
	{
		newv->exported = 0;
		newv->aff_env = false;
	}
	env_list_add_back(env_list, newv);
	free(key);
	free(value);
}

static void	handle_no_cmd_name(t_command *cmd, const char *value)
{
	char	**args;

	args = malloc(sizeof(char *) * 2);
	if (!args)
		return ;
	cmd->cmd_name = ft_strdup(value);
	args[0] = ft_strdup(value);
	args[1] = NULL;
	cmd->args = args;
}

static void	handle_args_realloc(t_command *cmd, const char *value)
{
	int		i;
	char	**new_args;

	i = 0;
	while (cmd->args && cmd->args[i])
		i++;
	new_args = malloc(sizeof(char *) * (i + 2));
	if (!new_args)
		return ;
	new_args[i + 1] = NULL;
	new_args[i] = ft_strdup(value);
	while (i > 0)
	{
		i--;
		new_args[i] = cmd->args[i];
	}
	free(cmd->args);
	cmd->args = new_args;
}

void	add_argument_or_cmd_name(t_command *cmd, const char *value, t_shell *s)
{
	int	check;

	check = is_key_value_assignment(value);
	if (!cmd->cmd_name && check == 1 && ft_strncmp(value, "export", 6) != 0)
	{
		update_or_add_local_var(&s->env_list, value);
		return ;
	}
	if (!cmd->cmd_name && check == 1 && ft_strncmp(value, "export", 6) == 0)
		return ;
	if (!cmd->cmd_name)
	{
		handle_no_cmd_name(cmd, value);
		return ;
	}
	handle_args_realloc(cmd, value);
}
