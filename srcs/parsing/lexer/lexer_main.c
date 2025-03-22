/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_main.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 00:41:19 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/22 23:28:30 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	skip_spaces(const char *line, int *i)
{
	while(line[*i] == ' ' || line[*i] == '\t')
		(*i)++;
}

static int	handle_line_char(const char *line, int *i, t_token **tokens)
{
	if (line[*i] == '&' || line[*i] == ';'
		|| line[*i] == '(' || line

static char	*lexer_substr(const char *line, int start, int end)
{
	char	*sub;
	int		len;
	int		i;

	sub = NULL;
	i = 0;
	len = end - start;
	if (len <= 0)
		return (ft_strdup(""));
	sub = (char *)malloc(sizeof(char) * (len + 1));
	if (!sub)
		return (NULL);
	while (i < len)
	{
		sub[i] = line[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

static void	lexer_add_word(t_token **list, const char *line, int start, int end)
{
	char	*sub;

	sub = NULL;
	sub = lexer_substr(line, start, end);
	if (sub && sub[0] != '\0')
		lexer_add(list, sub, TOK_WORD);
	if (sub)
		free(sub);
}

static int	handle_special(t_token **list, const char *line, int *i)
{
	if (line[*i] == '|')
	{
		lexer_add(list, "|", TOK_PIPE);
		*i = *i + 1;
		return (1);
	}
	return (0);
}

static t_lexstate	lexer_state_default(t_token **tokens, const char *line,
		int *i, int *start)
{
	int	special;

	special = handle_special(tokens, line, i);
	if (special == 1)
	{
		lexer_add_word(tokens, line, *start, *i - 1);
		*start = *i;
		return (STATE_DEFAULT);
	}
	if (line[*i] == ' ' || line[*i] == '\t')
	{
		lexer_add_word(tokens, line, *start, *i);
		skip_spaces(line, i);
		*start = *i;
		return (STATE_DEFAULT);
	}
	if (line[*i] == '\'')
	{
		lexer_add_word(tokens, line, *start, *i);
		*i = *i + 1;
		*start = *i;
		return (STATE_IN_SQ);
	}
	else if (line[*i] == '\"')
	{
		lexer_add_word(tokens, line, *start, *i);
		*i = *i + 1;
		*start = *i;
		return (STATE_IN_DQ);
	}
	else
		*i = *i + 1;
	return (STATE_DEFAULT);
}

static t_lexstate	lexer_state_squote(t_token **tokens, const char *line, int *i, int *start)
{
	if (line[*i] == '\0')
	{
		lexer_add_word(tokens, line, *start, *i);
		return (STATE_DEFAULT);
	}
	if (line[*i] == '\'')
	{
		lexer_add_word(tokens, line, *start, *i);
		*i = *i + 1;
		*start = *i;
		return (STATE_DEFAULT);
	}
	*i = *i + 1;
	return (STATE_IN_SQ);
}

static t_lexstate	lexer_state_dquote(t_token **tokens, const char *line, int *i, int *start)
{
	if (line[*i] == '\0')
	{
		lexer_add_word(tokens, line, *start, *i);
		return (STATE_DEFAULT);
	}
	if (line[*i] == '\"')
	{
		lexer_add_word(tokens, line, *start, *i);
		*i = *i + 1;
		*start = *i;
		return (STATE_DEFAULT);
	}
	*i = *i + 1;
	return (STATE_IN_DQ);
}

t_token	*lexer(const char *line)
{
	t_token		*tokens;
	t_lexstate	state;
	int			i;
	int			start;

	tokens = NULL;
	state = STATE_DEFAULT;
	i = 0;
	start = 0;
	while (line && line[i])
	{
		if (state == STATE_DEFAULT)
			state = lexer_state_default(&tokens, line, &i, &start);
		else if (state == STATE_IN_SQ)
			state = lexer_state_squote(&tokens, line, &i, &start);
		else if (state == STATE_IN_DQ)
			state = lexer_state_dquote(&tokens, line, &i, &start);
	}
	if (state == STATE_DEFAULT)
		lexer_add_word(&tokens, line, start, i);
	else
		lexer_add_word(&tokens, line, start, i);
	return (tokens);
}
