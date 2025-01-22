/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:25:21 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/20 17:26:26 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "env.h"

typedef enum e_token_type
{
	TOKEN_COMMAND,
	TOKEN_ARG,
	TOKEN_PIPE,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC,
	TOKEN_DOLLAR,
	TOKEN_EOF,
}	t_token_type;

typedef struct s_command
{
	char				*cmd_name;
	char				**args;
	char				*input_file;
	char				*output_file;
	int					pipe;
	int					append_mode;
	char				*heredoc_delim;
	int					error_pipe;
	struct s_command	*next;
	int					exit_status;
}	t_command;

t_command	*parse_input(const char *input);
void		simulate_command(const char *input, t_env *env_list);

#endif
