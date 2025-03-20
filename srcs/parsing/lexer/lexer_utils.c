/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 00:28:56 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/27 00:40:17 by xlebecq          ###   ########.fr       */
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

	tmp = NULL;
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

void	free_token_list(t_token **lst)
{
	t_token	*cur;
	t_token	*nxt;

	cur = NULL;
	nxt = NULL;
	if (!lst || !*lst)
		return ;
	cur = *lst;
	while (cur)
	{
		nxt = cur->next;
		if (cur->value)
			free(cur->value);
		free(cur);
		cur = nxt;
	}
	*lst = NULL;
}

void	lexer_add(t_token **list, const char *str, t_tok_type type)
{
	char	*dup;
	t_token	*new;

	dup = NULL;
	new = NULL;
	dup = ft_strdup(str);
	new = create_token(dup, type);
	add_token(list, new);
}
