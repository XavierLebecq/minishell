/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/05 00:58:32 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/05 22:27:13 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/*----------------------------------------------------------------------------*/
/*                                 INCLUDES                                   */
/*----------------------------------------------------------------------------*/

# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <unistd.h>

/*----------------------------------------------------------------------------*/
/*								   STRUCTURES                                 */
/*----------------------------------------------------------------------------*/

typedef struct s_command
{
	char	*cmd_name;
	char	**args;
	char	*input_file;
	char	*output_file;
	int		pipe;
}	t_command;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

int		handle_prompt_iteration(const char *user);
int		ft_prompt_loop(void);
char	*ft_strjoin(char const *s1, char const *s2);
int		ft_strlen(const char *str);

#endif
