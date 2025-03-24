/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 00:28:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/24 04:07:51 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_token	*create_token(char *value, t_tok_type type)
{
	t_token	*new_token;

	new_token = NULL;
	new_token = (t_token *)malloc(sizeof(t_token));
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

void	lexer_add(t_token **list, const char *str, t_tok_type type)
{
	t_token	*new;
	char	*dup;

	if (!str)
		return;
	dup = ft_strdup(str);
	if (!dup)
		return ;
	new = create_token(dup, type);
	if (!new)
	{
		free(dup);
		return ;
	}
	add_token(list, new);
}

void	free_token_list(t_token **lst)
{
	t_token	*cur;
	t_token	*nxt;

	if (!lst || !*lst)
		return ;
	cur = *lst;
	while (cur)
	{
		nxt = cur->next;
		free(cur->value);
		free(cur);
		cur = nxt;
	}
	*lst = NULL;
}


