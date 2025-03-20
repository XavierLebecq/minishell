/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/26 01:34:27 by xlebecq           #+#    #+#             */
/*   Updated: 2025/03/19 06:52:02 by xlebecq          ###   ########.fr       */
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

int	display_export_error(const char *arg)
{
	ft_putstr_fd("minishell: export: '", STDERR_FILENO);
	ft_putstr_fd((char *)arg, STDERR_FILENO);
	ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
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

void	update_or_add_env(t_env **env_list, const char *arg)
{
	char	*equal_sign;
	char	*key;
	char	*value;
	size_t	len;

	equal_sign = ft_strchr(arg, '=');
	if (!equal_sign)
		return ;
	len = equal_sign - arg;
	key = ft_substr(arg, 0, len);
	value = ft_strdup(equal_sign + 1);
	if (!key && !value)
		return ((void)(free(key), free(value)));
	remove_env_var(env_list, key);
	env_list_add_back(env_list, env_list_new_node(key, value));
	free(key);
	free(value);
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
		env_list_add_back(env_list, newv);
		return ;
	}
	new_val = ft_strjoin(existing->value, to_append);
	if (!new_val)
		return ;
	free(existing->value);
	existing->value = new_val;
}
