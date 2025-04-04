/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_dollars2.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/22 21:49:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/04 02:35:57 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
** Cette structure sert à stocker les infos durant l'expansion :
** - result  : buffer où l'on stocke le résultat final
** - i, j    : indices pour parcourir 'input' et remplir 'result'
** - capacity: taille allouée pour 'result'
*/

static void	expand_append(t_expando *e, const char *str)
{
	size_t	len_str;
	size_t	new_capacity;
	char	*new_buf;

	if (!str)
		return ;
	len_str = ft_strlen(str);
	/*
	** On vérifie qu'on a assez de place pour copier la suite,
	** sinon on réalloue un buffer plus grand.
	*/
	if (e->j + len_str + 1 >= e->capacity)
	{
		new_capacity = e->capacity;
		while (e->j + len_str + 1 >= new_capacity)
			new_capacity *= 2;
		new_buf = malloc(new_capacity * sizeof(char));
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

	/* Si juste après '$' on n'a ni alphanum, ni '_', ni '?', 
	** on ne fait pas d'expansion. Exemple: $"
	*/
	if (input[e->i + 1]
		&& !ft_isalnum(input[e->i + 1])
		&& input[e->i + 1] != '_'
		&& input[e->i + 1] != '?')
	{
		expand_append(e, "$");
		e->i++;
		return ;
	}
	/* Sinon, on fait l'expansion classique. */
	expanded = expand_one_dollar_var(shell, &input[e->i]);
	expand_append(e, expanded);
	free(expanded);

	/* Calcul du nombre de caractères consommés : $ + key */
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

/*
** Nouveau petit helper pour gérer le cas "$"HOME" ou "$''HOME"
** On saute '$' + la quote, on collecte le texte jusqu'à la quote fermante
** sans faire d'expansion. On stocke le résultat brut dans e->result.
*/
static void	handle_dollar_quote(const char *input, t_expando *e)
{
	char	quote;
	int		start;
	char	*raw;

	quote = input[e->i + 1];
	e->i += 2; /* On saute '$' et la quote */
	start = e->i;
	while (input[e->i] && input[e->i] != quote)
		e->i++;
	raw = ft_substr(input, start, e->i - start);
	expand_append(e, raw);
	free(raw);
	if (input[e->i] == quote)
		e->i++; /* On saute la quote fermante si on l'a trouvée */
}

/*
** On modifie handle_char() pour ajouter la détection du "$" suivi de " ou '
** => on capture la chaîne brute jusqu'à la fermeture de la quote,
**    SANS expansion de variable.
*/
static void	handle_char(t_shell *shell, const char *input, t_expando *e)
{
	char	tmp[2];

	/* Cas "\$" : on veut juste afficher '$' littéral */
	if (input[e->i] == '\\' && input[e->i + 1] == '$')
	{
		expand_append(e, "$");
		e->i += 2;
	}
	/* Cas "$" + guillemet : on applique handle_dollar_quote() */
	else if (input[e->i] == '$'
		&& (input[e->i + 1] == '"' || input[e->i + 1] == '\''))
	{
		handle_dollar_quote(input, e);
	}
	/* Cas "$" classique : on tente l'expansion */
	else if (input[e->i] == '$')
	{
		handle_dollar(shell, input, e);
	}
	/* Sinon, on recopie juste le caractère */
	else
	{
		tmp[0] = input[e->i];
		tmp[1] = '\0';
		expand_append(e, tmp);
		e->i++;
	}
}

/*
** Fonction principale appelée pour tout expand de dollars.
** On parcourt la string, et on gère au fil de l'eau les caractères
** ou séquences spéciales.
*/
char	*expand_dollars_in_string(t_shell *shell, const char *input)
{
	t_expando	e;

	if (!input)
		return (NULL);
	e.capacity = ft_strlen(input) + 64;
	e.result = malloc(sizeof(char) * e.capacity);
	if (!e.result)
		return (NULL);
	e.i = 0;
	e.j = 0;
	while (input[e.i])
		handle_char(shell, input, &e);
	e.result[e.j] = '\0';
	return (e.result);
}

