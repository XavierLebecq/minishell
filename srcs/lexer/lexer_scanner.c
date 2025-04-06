/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_scanner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/23 19:37:55 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/06 21:26:02 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	handle_multi_pipes(const char *line, int *i, t_token **tokens)
{
	int		start;
	int		count;
	char	*pipeval;

	start = *i;
	while (line[*i] == '|')
		(*i)++;
	count = *i - start;
	if (count == 1)
		pipeval = ft_strdup("|\n");
	else
		pipeval = ft_strdup("||\n");
	if (!pipeval)
		return ;
	lexer_add(tokens, pipeval, TOK_PIPE);
	free(pipeval);
}

char	*read_word(const char *line, int *i, t_shell *shell)
{
	char	buffer[1024];
	int		j;

	j = 0;
	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		if (line[*i] == '\'' || line[*i] == '\"') {
			dprintf(2, "\t%d:%s -> read_word\n", __LINE__, __FILE_NAME__);
			read_quoted_part(line, i, buffer, &j, shell);
		}
		else
		{
			buffer[j] = line[*i];
			j++;
			(*i)++;
		}
	}
	buffer[j] = '\0';
	dprintf(2, "\t%d:%s -> read_word : %s (RESULT)\n", __LINE__, __FILE_NAME__, buffer);
	return (ft_strdup(buffer));
}

void    read_quoted_part(const char *line, int *i, char *buffer, int *buf_i, t_shell *shell)
{
	printf("FONCTION de FILS DE PUTE");
    char quote;
    char *expanded;
    //int  start;

    quote = line[*i];
    // On saute le guillemet ouvrant
    (*i)++;

    while (line[*i] && line[*i] != quote)
    {
        // 1. Si on détecte un '$', on traite l'expansion
        if (line[*i] == '$')
        {
            // Logique d’expansion
            expanded = expand_one_dollar_var(shell, &line[*i]);
            // Calcule la longueur correspondant à la variable dans la chaîne
            // (ex: si c'est $? --> avance de 2, sinon on récupère la clé)
            // On peut réutiliser get_var_key pour connaître la taille.
            
            int delta = 1; // Par défaut, on saute 1 pour le '$'
            if (line[*i + 1] == '?')
                delta = 2;
            else
            {
                char *tmp_var = get_var_key(&line[*i + 1]);
                if (tmp_var)
                {
                    delta = 1 + (int)ft_strlen(tmp_var);
                    free(tmp_var);
                }
            }

            // On copie la chaîne expandue dans le buffer
            if (expanded)
            {
                // Ajoute expanded dans buffer
                int k = 0;
                while (expanded[k])
                    buffer[(*buf_i)++] = expanded[k++];
                free(expanded);
            }
            // On avance le pointeur global de i pour sauter la variable
            (*i) += delta;
        }
        else
        {
            // 2. Sinon, cas normal : on copie le caractère dans le buffer
            buffer[*buf_i] = line[*i];
            (*buf_i)++;
            (*i)++;
        }
    }

    // Fermer la chaîne lue
    buffer[*buf_i] = '\0';
    // Si on est sorti parce qu’on a croisé le guillemet fermant
    if (line[*i] == quote)
        (*i)++;
}

static void	read_dollar_quote_token(const char *line, int *i, t_token **tokens)
{
	char	quote;
	int		start;
	char	*token_value;

	quote = line[*i + 1];
	start = *i;
	*i += 2;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
		(*i)++;
	token_value = ft_substr(line, start, *i - start);
	lexer_add(tokens, token_value, TOK_WORD);
	free(token_value);
}

int	handle_input(const char *input, int *i, t_token **tokens)
{
	if (input[*i] == '$' && (input[*i + 1] == '"' || input[*i + 1] == '\''))
	{
		read_dollar_quote_token(input, i, tokens);
		return (1);
	}
	if (input[*i] == '&' || input[*i] == ';'
		|| input[*i] == '(' || input[*i] == ')')
	{
		handle_unexpected_symbols(input, i, tokens);
		return (1);
	}
	if (input[*i] == '|')
	{
		handle_multi_pipes(input, i, tokens);
		return (1);
	}
	if (input[*i] == '<' || input[*i] == '>')
	{
		handle_multi_redirections(input, i, tokens);
		return (1);
	}
	return (0);
}
