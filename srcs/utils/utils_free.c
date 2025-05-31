/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 19:02:28 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/31 13:43:18 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_command_list(t_command *cmd)
{
	t_command	*next;
	int			i;
	char		**delims;

	while (cmd)
	{
		next = cmd->next;
		if (cmd->cmd_name)
			free(cmd->cmd_name);
		if (cmd->args)
		{
			i = 0;
			while (cmd->args[i])
				free(cmd->args[i++]);
			free(cmd->args);
		}
		if (cmd->input_file)
			free(cmd->input_file);
		if (cmd->output_file)
			free(cmd->output_file);
<<<<<<< HEAD
		delims = cmd->heredoc_delim;
		while(*delims)
			free(*(delims++));
=======
		i = 0;
		while (cmd->heredoc_delim[i] && i < MAX_HEREDOC)
			free(cmd->heredoc_delim[i++]);
>>>>>>> temp
		free(cmd);
		cmd = next;
	}
}

void	free_partial_env_array(char **env_array, int count)
{
	int	i;

	if (!env_array)
		return ;
	i = 0;
	while (i < count)
	{
		if (env_array[i])
		{
			free(env_array[i]);
			env_array[i] = NULL;
		}
		i++;
	}
	free(env_array);
	env_array = NULL;
}

void	free_str_array(char **array)
{
	int	i;

	if (!array)
		return ;
	i = 0;
	while (array[i])
	{
		free(array[i]);
		i++;
	}
	free(array);
}

void	free_env_list(t_env **env)
{
	t_env	*tmp;
	t_env	*next;

	if (!env || !*env)
		return ;
	tmp = *env;
	while (tmp)
	{
		next = tmp->next;
		free(tmp->key);
		free(tmp->value);
		free(tmp);
		tmp = next;
	}
	*env = NULL;
}

void	free_token_list(t_shell *shell)
{
	t_token	*cur;
	t_token	*nxt;

	if (!shell || !shell->tokens)
		return ;
	cur = shell->tokens;
	while (cur)
	{
		nxt = cur->next;
		free(cur->value);
		free(cur);
		cur = nxt;
	}
	shell->tokens = NULL;
}
