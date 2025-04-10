#include "libft.h"
#include "minishell.h"

/**
 * @brief check if the string is a valid variable name
 *
 * @param str name of the expand to check
 * @return true if the string is a valid variable name overwise false
 */
static bool	ft_is_valid_varname(const char *str) {
	size_t	i;

	i = 0;
	while (str[i] && str[i] != ' ' && str[i] != '$') 
	{
		if (!ft_isalnum(str[i]) && str[i] != '_' && (str[i] != '?' && str[i] != '$'))
			return (false);
		i++;
	}
	return (true);
}

/**
 * @brief check if the char ended the expansion
 *
 * @param c char to check
 * @return true if the char ended the expansion overwise false
 */
static bool	end_expand(char c){
	if (c == '\0' || c == '|' || c == ';' || ft_isdigit(c) || c == ' ')
		return (true);
	return (false);
}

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

static void read_squoted_part(const char *input, int *i, char *buffer, int *j)
{
	if (input[*i] == '\'' && input[*i + 1] == ' ')
	{
		buffer[*j] = ' ';
		(*j)++;
		*i += 2;
	}
	else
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

char	*read_word(const char *line, int *i, t_shell *shell)
{
	char	buffer[1024];
	bool	in_squote;
	char	*expanded;
	int		delta;
	int		j;
	int		k;

	j = 0;
	k = 0;
	delta = 1;
	in_squote = false;
	while (line[*i]
		&& line[*i] != ' ' && line[*i] != '\t'
		&& line[*i] != '|' && line[*i] != '>'
		&& line[*i] != '<')
	{
		if (line[*i] == '\'')
		{
			(*i)++;
			read_squoted_part(line, i, buffer, &j);
		}
		else if (in_squote == false && line[*i] == '\"')
			read_dquoted_part(line, i, buffer, &j, shell);
		else if (in_squote == false && line[*i] == '$' && ft_is_valid_varname(line + (*i + 1)) && (*i == 0 || line[*i - 1] != '\\'))
		{
			while (!end_expand(line[*i]))
			{
				if (line[*i] == '$' && line[*i + 1] != '\0'&& (*i == 0 || line[*i - 1] != '\\'))
				{
					expanded = expand_one_dollar_var(shell, &line[*i]);
					if (line[*i + 1] == '?')
						delta = 2;
					else
						if (get_var_key(&line[*i + 1]))
							delta = 1 + ft_strlen(get_var_key(&line[*i + 1]));
					if (expanded)
					{
						k = 0;
						while (expanded[k])
							buffer[(j)++] = expanded[k++];
						free(expanded);
					}
					(*i) += delta;
				}
				else
				{
					if (line[*i] == '\\' && line[*i + 1] == '$')
					{
						(*i)++;
					}
					else
					{
						buffer[j] = line[*i];
						(j)++;
						(*i)++;
					}
				}
			}
			buffer[j] = '\0';
		}
		else
		{
			if (line[*i] == '\\' && line[*i + 1] == '$')
				*i += 1;
			else
			{
				buffer[j] = line[*i];
				j++;
				(*i)++;
			}
		}
	}
	buffer[j] = '\0';
	if (ft_strlen(buffer))
		return (ft_strdup(buffer));
	return (NULL);
}

// tab i / buf_i
void	read_dquoted_part(const char *line, int *i, char *buffer, int *buf_i, t_shell *shell)
{
	char	quote;
	char	*expanded;
	int		delta;
	int		k;

	k = 0;
	quote = line[*i];
	(*i)++;
	delta = 1;
	if (line[*i] == '\"' && line[*i + 1] == ' ')
	{
		buffer[*buf_i] = ' ';
		(*buf_i)++;
		(*i) += 2;
	}
	else
	{
		while (line[*i] && line[*i] != quote)
		{
			if (line[*i] == '$')
			{
				expanded = expand_one_dollar_var(shell, &line[*i]);
				if (line[*i + 1] == '?')
					delta = 2;
				else
					if (get_var_key(&line[*i + 1]))
						delta = 1 + ft_strlen(get_var_key(&line[*i + 1]));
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

static void	read_dollar_quote_token(const char *line, int *i, t_token **tokens)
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
}

int	handle_input(const char *input, int *i, t_token **tokens)
{
	if (input[*i] == '$' && input[*i + 1] == '\'' && input[*i + 2] == '\'')
	{
		*i += 3;
		return 1;
	}

	if (input[*i] == '$' && input[*i + 1] == '"' && input[*i + 2] == '"')
	{
		*i += 3;
		return 1;
	}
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
