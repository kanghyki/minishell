/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jokang <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/25 16:30:57 by jokang            #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	ft_execute(t_argument *argument, int is_parent)
{
	char			*pa_path;
	char			*command;
	enum e_btype	bull_type;

	command = argument->pa_argument[COMMAND_POSITION];
	bull_type = INVAILD;
	if (is_builtin(command, &bull_type) == true)
	{
		ft_builtin(argument, bull_type, is_parent);
		return ;
	}
	if (ft_strchr(command, '/') != NULL)
	{
		ft_execute_path(argument);
		ft_execute_error(command, true, is_parent);
	}
	pa_path = ft_search_command_path(argument->env, command);
	if (pa_path != NULL)
	{
		ft_execute_nopath(argument, pa_path);
		ft_execute_error(pa_path, true, is_parent);
	}
	if (ft_is_command_dir())
		ft_execute_except_case(argument);
	ft_execute_error(argument->pa_argument[0], false, is_parent);
}

int	ft_execute_path(t_argument *arg)
{
	char	**env;

	env = ft_bstenv_to_dpenv(arg->env);
	g_exit = execve(arg->pa_argument[COMMAND_POSITION], arg->pa_argument, env);
	ft_remove_copy_env(env);
	return (0);
}

/* is_found: execve() was tried, so errno tells why it failed */
void	ft_execute_error(char *command, int is_found, int is_parent)
{
	if (is_found == false)
		ft_error(EXE_CMD_NOT, command, is_parent);
	else if (errno == ENOENT || errno == ENOTDIR)
		ft_error(EXE_NO_FILE, command, is_parent);
	else
		ft_error(EXE_PERMISSION, command, is_parent);
}
