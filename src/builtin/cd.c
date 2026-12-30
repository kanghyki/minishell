/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kanghyki <kanghyki@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/24 02:42:38 by kanghyki          #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

char	*ft_get_cdstr(t_argument *arg)
{
	char	*key;
	char	*cdstr;
	t_env	*find;

	cdstr = NULL;
	key = NULL;
	if (ft_get_length_2d_arr(arg->pa_argument) == 1)
		key = "HOME";
	else if (ft_strcmp(arg->pa_argument[1], "-") == 0)
		key = "OLDPWD";
	if (key == NULL)
		cdstr = ft_strdup(arg->pa_argument[1]);
	else
	{
		find = ft_env_search(arg->env, ft_strdup(key));
		if (find != NULL)
			cdstr = ft_strdup(find->pa_value);
	}
	return (cdstr);
}

static void	ft_env_insert_path(t_env_root *env, char *key, char *pa_path)
{
	if (pa_path != NULL)
		ft_env_insert(env, ft_strdup(key), pa_path);
}

void	ft_execute_cd(t_argument *arg, int is_parent)
{
	char	*cdstr;
	char	*pa_old;

	cdstr = ft_get_cdstr(arg);
	if (cdstr == NULL && arg->pa_argument[1] == NULL)
		return (ft_error(CD_NO_SET, ft_strdup("HOME"), is_parent));
	if (cdstr == NULL)
		return (ft_error(CD_NO_SET, ft_strdup("OLDPWD"), is_parent));
	pa_old = getcwd(NULL, 0);
	if (chdir(cdstr) == -1)
	{
		free(pa_old);
		if (errno == ENOTDIR)
			return (ft_error(CD_NOT_DIR, (void *)cdstr, is_parent));
		return (ft_error(CD_NO_DIR, (void *)cdstr, is_parent));
	}
	free(cdstr);
	ft_env_insert_path(arg->env, "OLDPWD", pa_old);
	ft_env_insert_path(arg->env, "PWD", getcwd(NULL, 0));
	if (is_parent == 0)
		exit(0);
	g_exit = 0;
}
