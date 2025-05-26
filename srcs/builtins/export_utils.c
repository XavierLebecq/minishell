/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/26 01:34:27 by xlebecq           #+#    #+#             */
/*   Updated: 2025/05/26 09:38:38 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(const char *str)
{
	int	i;

	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (0);
	i = 1;
	while (str[i] && str[i] != '=' && !(str[i] == '+' && str[i + 1] == '='))
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	handle_export_plus(t_env **env_list, const char *arg)
{
	char	*plus_sign;
	char	*key;
	char	*value;

	plus_sign = ft_strnstr(arg, "+=", ft_strlen(arg));
	if (!plus_sign)
		return ;
	key = ft_substr(arg, 0, plus_sign - arg);
	value = ft_strdup(plus_sign + 2);
	if (!key || !value)
		return ((void)(free(key), free(value)));
	update_or_add_env_plus(env_list, key, value);
	free(key);
	free(value);
}

void	update_or_add_env(t_env **env_list, const char *arg, t_shell *shell)
{
	t_env		*newv;
	t_env_items	env;

	env.bad_char = 0;
	env.equal_sign = ft_strchr(arg, '=');
	if (!env.equal_sign)
		return ;
	env.len = env.equal_sign - arg;
	env.key = ft_substr(arg, 0, env.len);
	env.value = ft_strdup(env.equal_sign + 1);
	if (!env.key || !env.value)
		return ((void)(free(env.key), free(env.value)));
	if (contains_forbidden_chars(env.value, &env.bad_char))
	{
		print_unexpected_token(shell, &env);
		return ;
	}
	remove_env_var(env_list, env.key);
	newv = env_list_new_node(env.key, env.value);
	if (newv)
		newv->exported = 1;
	env_list_add_back(env_list, newv);
	free(env.key);
	free(env.value);
}

void	update_or_add_env_plus(t_env **env_list, const char *key,
								const char *to_append)
{
	t_env	*existing;
	char	*new_val;
	t_env	*newv;

	existing = get_env_node(*env_list, key);
	if (!existing)
	{
		newv = env_list_new_node(key, to_append);
		newv->exported = 1;
		env_list_add_back(env_list, newv);
		return ;
	}
	new_val = ft_strjoin(existing->value, to_append);
	if (!new_val)
		return ;
	free(existing->value);
	existing->value = new_val;
}
