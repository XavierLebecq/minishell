/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/17 15:40:26 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/19 04:36:34 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

/*----------------------------------------------------------------------------*/
/*                                STRUCTURE                                   */
/*----------------------------------------------------------------------------*/

/*
 * Linked list structure for environment variables.
*/

typedef struct s_env
{
	char			*key;
	char			*value;
	int				exported;
	struct s_env	*next;
}	t_env;

/*----------------------------------------------------------------------------*/
/*                            FUNCTION_PROTOTYPES                             */
/*----------------------------------------------------------------------------*/

/* Env list management */

t_env	*env_list_init(char **envp);
t_env	*env_list_new_node(const char *key, const char *value);
void	env_list_add_back(t_env **lst, t_env *new_node);
void	free_env_list(t_env **env);

/* Env access & removal */

char	*get_env_value(t_env *env_list, const char *key);
int		remove_env_var(t_env **env_list, const char *key);
t_env	*get_env_node(t_env *env_list, const char *key);
int		is_valid_identifier(const char *str);
void	handle_export_plus(t_env **env_list, const char *arg);

/* Env parsing & utilities */

char	*get_key(char *env_str);
char	*get_value(const char *env_str);

/* Env conversion */

char	**convert_env_list_to_array(t_env *env_list);
void	free_partial_env_array(char **env_array, int count);

/* Sorting & printing */

void	sort_env_array(char **env_array);
int		parse_env_entry(const char *env, char **key, char **value);
void	print_declare_x(const char *key, const char *value);
void	ft_print_env_entry(const char *env);
void	print_env_sorted(char **sorted_env);

#endif
