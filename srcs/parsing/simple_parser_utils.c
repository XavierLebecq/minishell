/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_parser_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 21:24:34 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/20 21:28:51 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


static int	is_key_value_assignment(const char *word)
{
	int	i;
	int	check;

	check = check_first_char(word);
	if (check == 0)
		return (0);
	i = 1;
	while (word[i] && word[i] !=  '=')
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

void	add_argument_or_cmd_name(t_command *cmd, const char *value, t_shell *s)
{
	int	check;

	check = is_key_value_assignement(value);
	if (!cmd->cmd_name && check == 1)
	{
		update_or_add_env(&s->env_list, value);
		return ;
	}
	if (!cmd->cmd_name)
	{
		handle_no_cmd_name(cmd, value);
		return ;
	}
	handle_args_realloc(cmd, value);
}
