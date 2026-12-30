/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jokang <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/25 16:31:09 by jokang            #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

int	ft_execute_nopath(t_argument *arg, char *pa_path)
{
	char	**env;

	free(arg->pa_argument[COMMAND_POSITION]);
	arg->pa_argument[COMMAND_POSITION] = pa_path;
	env = ft_bstenv_to_dpenv(arg->env);
	g_exit = execve(pa_path, arg->pa_argument, env);
	ft_remove_copy_env(env);
	return (0);
}

static bool	ft_is_in_dir(char *command, char *path)
{
	struct dirent	*ent;
	DIR				*dir;
	bool			is_found;

	dir = opendir(path);
	if (dir == NULL)
		return (false);
	is_found = false;
	ent = readdir(dir);
	while (ent != NULL && is_found == false)
	{
		if (ft_strcmp(command, ent->d_name) == 0)
			is_found = true;
		ent = readdir(dir);
	}
	closedir(dir);
	return (is_found);
}

void	ft_find_dir_pos(char *command, char **pa_directories, int *p)
{
	int	i;

	i = 0;
	while (pa_directories[i] != NULL)
	{
		if (ft_is_in_dir(command, pa_directories[i]) == true)
		{
			*p = i;
			return ;
		}
		++i;
	}
}

char	*ft_search_command_path(t_env_root *root, char *command)
{
	char	*env_path;
	char	**pa_directories;
	int		position;
	char	*command_with_path;
	t_env	*env_path_node;

	env_path_node = ft_env_search(root, ft_strdup("PATH"));
	if (env_path_node == NULL)
		env_path = NULL;
	else
		env_path = env_path_node->pa_value;
	if (env_path == NULL)
		return (NULL);
	pa_directories = ft_split(env_path, ':');
	position = -1;
	ft_find_dir_pos(command, pa_directories, &position);
	if (position < 0)
	{
		ft_free_command(pa_directories);
		return (NULL);
	}
	command_with_path = ft_join_path_command(pa_directories[position], command);
	ft_free_command(pa_directories);
	return (command_with_path);
}
