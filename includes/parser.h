/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:25:21 by xlebecq           #+#    #+#             */
/*   Updated: 2025/02/27 03:01:54 by xlebecq          ###   ########.fr       */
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

typedef struct s_shell	t_shell;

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
int			print_parse_error(const char *token);
t_command	*init_command(void);

#endif
