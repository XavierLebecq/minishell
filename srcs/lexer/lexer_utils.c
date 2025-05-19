/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 00:28:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/19 21:54:32 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	ft_is_valid_start_varname(const char *str)
{
	size_t	i;

	i = 0;
	if (!ft_isalnum(str[i]) && str[i] != '_' && (str[i] != '?'
			&& str[i] != '$'))
		return (false);
	i++;
	return (true);
}

static t_token	*create_token(char *value, t_tok_type type)
{
	t_token	*new_token;

	new_token = (t_token *)ft_calloc(sizeof(t_token), 1);
	if (!new_token)
		return (NULL);
	new_token->value = value;
	new_token->type = type;
	new_token->next = NULL;
	return (new_token);
}

static void	add_token(t_token **list, t_token *new)
{
	t_token	*tmp;

	if (!new)
		return ;
	if (!*list)
	{
		*list = new;
		return ;
	}
	tmp = *list;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	lexer_add(t_shell *shell, const char *str, t_tok_type type)
{
	t_token	*new;
	char	*dup;

	if (!str)
		return ;
	dup = ft_strdup(str);
	if (!dup)
		return ;
	new = create_token(dup, type);
	if (!new)
	{
		free(dup);
		return ;
	}
	add_token(&shell->tokens, new);
}

t_token	*get_last_token(t_token *list)
{
	t_token	*tmp;

	tmp = list;
	if (!tmp)
		return (NULL);
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}
