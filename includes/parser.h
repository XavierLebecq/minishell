/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:25:21 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/28 10:40:54 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

/*----------------------------------------------------------------------------*/
/*                                INCLUDE                                     */
/*----------------------------------------------------------------------------*/

# include "env.h"

/*----------------------------------------------------------------------------*/
/*                                STRUCTURES                                  */
/*----------------------------------------------------------------------------*/

typedef struct s_shell t_shell;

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

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

void		simulate_command(const char *input, t_shell *shell);
t_command	*build_command_list(char **seg, int *count);
int			print_parse_error(const char *token);
int			handle_redir_out(t_command *cmd, char **tok, int *i, int append);
int			handle_redir_in(t_command *cmd, char **tok, int *i, int heredoc);
int			parse_token_loop(t_command *cmd, char **tok, int *j);

#endif
