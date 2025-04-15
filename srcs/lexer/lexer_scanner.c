#include "libft.h"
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
		pipeval = ft_strdup("|");
	else
		pipeval = ft_strdup("||");
	if (!pipeval)
		return ;
	lexer_add(tokens, pipeval, TOK_PIPE);
	free(pipeval);
}

/**
 * @brief check if the string is a valid variable name
 *
 * @param str name of the expand to check
 * @return true if the string is a valid variable name overwise false
 */
static bool	ft_is_valid_start_varname(const char *str) {
	size_t	i;

	i = 0;
	if (!ft_isalnum(str[i]) && str[i] != '_' && (str[i] != '?' && str[i] != '$'))
		return (false);
	i++;
	return (true);
}

/**
 * @brief check if the char ended the expansion
 *
 * @param c char to check
 * @return true if the char ended the expansion overwise false
 */
/*static bool	end_expand(char c){
	if (c == '\0' || c == '|' || c == ';' || ft_isdigit(c) || c == ' ')
		return (true);
	return (false);
}
*/

static void read_squoted_part(const char *input, int *i, char *buffer, int *j)
{
	(*i)++;
	{
		while(input[*i] && input[*i] != '\'')
		{	
			buffer[*j] = input[*i];
			(*i)++;
			(*j)++;
		}
	}
	buffer[*j] = '\0';
	if (input[*i] == '\'')
		(*i)++;
}

size_t	ft_strslen(char **strs)
{
	size_t	i;
	size_t	k;

	k = 0;
	i = 0;
	while (strs[i])
	{
		k += ft_strlen(strs[i]);
		i++;
	}
	return (k);
}

void	ft_je_code_sans_chatgpt(char *expanded, t_token **tokens, int *i)
{
	char	**tableau;
	int		j;

	j = 0;
	tableau = ft_split(expanded, ' ');
	//(*i) += ft_strslen(tableau);
	printf("(*i) = %d\n", *i);
	while(tableau[j])
	{
		lexer_add(tokens, tableau[j], TOK_WORD);
		printf("tableau[j] = %s\n", tableau[j]);
		j++;
	}
	return ;
}

static void read_nquote_part(const char *line, int *i, char *buffer, int *j, t_shell *shell, t_token **tokens)
{
//	int k = 0;
	int delta = 0;
	char *expanded;
	char *tmp_var;

	while (line[*i] && line[*i] != ' ' && line[*i] != '"' && line[*i] != '\''
		&& line[*i] != '\t' && line[*i] != '>' && line[*i] != '<')
	{
		if (line[*i] == '\\')
		{
			if (line[*i + 1])
				buffer[(*j)++] = line[*i + 1];
			(*i) += 2;
			continue;
		}

		if (line[*i] == '$')
		{
			if (!ft_is_valid_start_varname(&line[*i + 1]))
			{
				if (line[*i + 1] != '"' && line[*i + 1] != '\'')
					buffer[(*j)++] = '$';
				(*i)++;
				continue;
			}
			if (!line[*i + 1])
			{
				buffer[(*j)++] = '$';
				(*i)++;
				continue;
			}
			expanded = expand_one_dollar_var(shell, &line[*i]);

			if (line[*i + 1] == '?')
				delta = 2;
			else
			{
				tmp_var = get_var_key(&line[*i + 1]);
				if (tmp_var)
				{
					delta = 1 + ft_strlen(tmp_var);
					free(tmp_var);
				}
				else
					delta = 1;
			}


			if (expanded)
			{
				ft_je_code_sans_chatgpt(expanded, tokens, i);
				free(expanded);
			}
			printf("line = %s\n", line);


/*			if (expanded)
			{
				k = 0;
				while (expanded[k]) {
					if (expanded[k] == ' ' && (expanded[k + 1] == ' ' || expanded[k + 1] == '\0'))
						k++;
					else
						buffer[(*j)++] = expanded[k++];
				}
				free(expanded);
			}*/
			printf("delta = %d\n", delta);
			printf("i2 = %d\n", *i);
			(*i) += delta;
			printf("i3 = %d\n", *i);
		}
		else
		{
			buffer[(*j)++] = line[*i];
			(*i)++;
		}
	}
}


void	read_dquoted_part(const char *line, int *i, char *buffer, int *buf_i, t_shell *shell)
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;
	char	*tmp_var;

	k = 0;
	quote = line[*i];
	(*i)++;
	delta = 1;
	{
		while (line[*i] && line[*i] != quote)
		{
			if (line[*i] == '\\')
			{
				buffer[(*buf_i)] = line[*i + 1];
				(*buf_i)++;
				(*i) += 2;
			}
			if (line[*i] == '$')
			{
				if (!ft_is_valid_start_varname(&line[*i + 1]))
				{
					buffer[(*buf_i)++] = '$';
					(*i)++;
					continue;
				}
				expanded = expand_one_dollar_var(shell, &line[*i]);
				if (line[*i + 1] == '?')
					delta = 2;
				else
				{
					tmp_var = get_var_key(&line[*i + 1]);
					if (tmp_var)
					{
						delta = 1 + ft_strlen(tmp_var);
						free(tmp_var);
					}
					else
						delta = 1;
				}
				if (expanded)
				{
					while (expanded[k])
						buffer[(*buf_i)++] = expanded[k++];
					free(expanded);
				}
				(*i) += delta;
			}
			else
			{
				buffer[*buf_i] = line[*i];
				(*buf_i)++;
				(*i)++;
			}
		}
		buffer[*buf_i] = '\0';
		if (line[*i] == quote)
			(*i)++;
	}
}

char	*read_word(const char *line, int *i, t_shell *shell, t_token **tokens)
{
	char	buffer[1024];
	int		j;
	int		empty_buffer;

	j = 0;
	empty_buffer = 0;

	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		empty_buffer |= (line[*i] == '\'' || line[*i] == '\"');
		if (line[*i] == '\'')
			read_squoted_part(line, i, buffer, &j);
		else if (line[*i] == '\"')
			read_dquoted_part(line, i, buffer, &j, shell);
		else
			read_nquote_part(line, i, buffer, &j, shell, tokens);
	}
	buffer[j] = '\0';
	if (empty_buffer || ft_strlen(buffer))
		return (ft_strdup(buffer));
	return (NULL);
}

/*static void	read_dollar_quote_token(const char *line, int *i, t_token **tokens)
{
	char	quote;
	int		start;
	char	*token_value;

	quote = line[*i + 1];
	start = *i += 2;
	*i += 2;
	while (line[*i] && line[*i] != quote)
		(*i)++;
	if (line[*i] == quote)
		(*i)++;
	token_value = ft_substr(line, start, *i - start - 1);
	lexer_add(tokens, token_value, TOK_WORD);
	free(token_value);
}*/

int	handle_input(const char *input, int *i, t_token **tokens)
{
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
