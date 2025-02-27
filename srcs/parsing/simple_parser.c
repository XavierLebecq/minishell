/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 19:12:08 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/27 17:35:45 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	add_argument_or_cmd_name(t_command *cmd, const char *value);
static int	is_line_all_spaces(const char *input);
static t_command	*parser(t_token *tokens);
static int	check_line_and_lexer(const char *input, t_shell *shell,
	t_token **tokens);

static void	add_argument_or_cmd_name(t_command *cmd, const char *value)
{
	if (!cmd->args)
	{
		cmd->cmd_name = ft_strdup(value);
		cmd->args = malloc(sizeof(char *) * 2);
		cmd->args[0] = ft_strdup(value);
		cmd->args[1] = NULL;
	}
	else
	{
		int		i;
		char	**new_args;
		
		i = 0;
		while (cmd->args[i])
			i++;
		new_args = malloc(sizeof(char *) * (i + 2));
		new_args[i + 1] = NULL;
		new_args[i] = ft_strdup(value);
		while (--i >= 0)
			new_args[i] = cmd->args[i];
		free(cmd->args);
		cmd->args = new_args;
	}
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

static t_command	*parser(t_token *tokens)
{
	t_command	*cmd_list;
	t_command	*cur;
	t_token		*tmp;

	cur = init_command();
	cmd_list = cur;
	tmp = tokens;
	while (tmp)
	{
		if (tmp->type == TOK_WORD)
			add_argument_or_cmd_name(cur, tmp->value);
		else if (tmp->type == TOK_PIPE)
		{
			cur->pipe = 1;
			cur->next = init_command();
			cur = cur->next;
		}
		tmp = tmp->next;
	}
	return (cmd_list);
}

static int	check_line_and_lexer(const char *input, t_shell *shell, t_token **tokens)
{
	if (!input || !*input || is_line_all_spaces(input))
	{
		shell->exit_status = 0;
		return (1);
	}
	*tokens = lexer(input);
	if (!*tokens)
	{
		shell->exit_status = 2;
		return (1);
	}
	return (0);
}

void	simulate_command(const char *input, t_shell *shell)
{
	t_token		*tokens;
	t_command	*cmds;
	int			stop;

	tokens = NULL;
	cmds = NULL;
	stop = check_line_and_lexer(input, shell, &tokens);
	if (stop)
		return ;
	cmds = parser(tokens);
	free_token_list(&tokens);
	if (!cmds)
	{
		shell->exit_status = 2;
		return ;
	}
	execute_pipeline(cmds, shell);
	shell->exit_status = cmds->exit_status;
	free_command_list(cmds);
}
