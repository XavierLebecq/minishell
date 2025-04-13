/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/25 10:38:10 by xlebecq           #+#    #+#             */
/*   Updated: 2025/04/13 21:46:49 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <errno.h>

/*
** Si le fichier est un répertoire, on affiche un message d'erreur
** et on libère la mémoire nécessaire.
*/
static int	check_if_directory(char *full_path, char **env_array)
{
	struct stat	st;

	if (stat(full_path, &st) == 0 && S_ISDIR(st.st_mode))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": Is a directory", STDERR_FILENO);
		free(full_path);
		free_str_array(env_array);
		return (1);
	}
	return (0);
}

/*
** Si on ne trouve pas la commande (find_executable() renvoie NULL),
** on affiche 'command not found' et on quitte.
*/
static void	handle_command_not_found(t_command *cmd, t_env **env_list, char *input)
{
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(cmd->cmd_name, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	free_env_list(env_list);
	free(input);
	free_command_list(cmd);
	exit(127);
}

/*
** On appelle execve. Si ça échoue, on gère l'erreur en affichant
** le message renvoyé par perror().
*/
static void	do_execve(char *full_path, t_command *cmd,
	char **env_array, t_env **env_list)
{
	rl_clear_history();
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	execve(full_path, cmd->args, env_array);
	/* En cas d'échec, on affiche l'erreur */
	ft_putstr_fd("minishell: ", STDERR_FILENO);
	ft_putstr_fd(full_path, STDERR_FILENO);
	ft_putstr_fd(": ", STDERR_FILENO);
	perror("");
	free(full_path);
	free_str_array(env_array);
	free_env_list(env_list);
	free_command_list(cmd);
	exit(126);
}

/*
** Fonction principale pour lancer le process enfant.
** On vérifie si le chemin existe, s'il est accessible,
** ou si c'est un répertoire, etc., afin d'imiter le comportement de bash.
*/
void	execute_child_process(t_command *cmd, t_env *env_list, char *input)
{
	char		**env_array;
	char		*full_path;
	struct stat	st;

	/* Cas particulier: si l'utilisateur tape ".." seul */
	if (ft_strcmp(cmd->cmd_name, "..") == 0)
		handle_command_not_found(cmd, &env_list, input);

	/* On essaie de trouver le chemin exécutable (soit via PATH, soit chemin direct). */
	full_path = find_executable(env_list, cmd->cmd_name);
	if (!full_path)
		handle_command_not_found(cmd, &env_list, input);

	env_array = convert_env_list_to_array(env_list);

	/* Vérifions si c'est un répertoire direct, sinon stat pour d'autres cas. */
	if (check_if_directory(full_path, env_array))
	{
		free_env_list(&env_list);
		free_command_list(cmd);
		exit(126);
	}

	/* On fait un stat pour déterminer si le fichier existe.
	** S'il n'existe pas -> "No such file or directory"
	** S'il n'a pas les permissions -> "Permission denied"
	*/
	if (stat(full_path, &st) < 0)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": No such file or directory", STDERR_FILENO);
		free_str_array(env_array);
		free(full_path);
		free_env_list(&env_list);
		free_command_list(cmd);
		exit(127);
	}
	else if (access(full_path, X_OK) != 0)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(full_path, STDERR_FILENO);
		ft_putendl_fd(": Permission denied", STDERR_FILENO);
		free_str_array(env_array);
		free(full_path);
		free_env_list(&env_list);
		free_command_list(cmd);
		exit(126);
	}
	/* Si tout est correct, on exécute. */
	do_execve(full_path, cmd, env_array, &env_list);
}

