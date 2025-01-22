/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:40:26 by xlebecq           #+#    #+#             */
/*   Updated: 2025/01/22 09:36:49 by xlebecq          ###   ########.fr       */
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

int		remove_env_var(t_env **env_list, const char *key);
void	sort_env_array(char **env_array);
t_env	*get_env_node(t_env *env_list, const char *key);

#endif
