/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:25:21 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/23 10:46:03 by xlebecq          ###   ########.fr       */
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

/* Possible token types if you implement a real parser. */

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


/*
 * Core structure representing a command:
 * - cmd_name: name of the commad
 * - args: array of arguments
 * - input_file / output_file: for redirection
 * - pipe/append_mode: flags for piping, append redirection
 * - next: pointer to the next command in a pipeline
 * - exist_status: store exit code if needed
 */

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

t_command	*parse_input(const char *input);
void		simulate_command(const char *input, t_env *env_list);


#endif
