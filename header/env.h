/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:40:26 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/20 16:23:53 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

t_env	*env_init_list(char **envp);
void	free_env_list(t_env **env);
char	*get_env_value(t_env *env_list, const char *key);
void	free_env_array(char **env_array);
void	free_partial_env_array(char **env_array, int count);

#endif
