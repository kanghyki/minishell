/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jokang <jokang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/24 02:39:45 by kanghyki          #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

void	ft_execute_unset(t_argument *arg, int is_parent)
{
	int	idx;
	int	status;

	status = 0;
	idx = 0;
	while (arg->pa_argument[++idx] != NULL)
	{
		if (ft_is_valid_key(arg->pa_argument[idx]) == false
			|| ft_is_dictionary(arg->pa_argument[idx]) == true)
		{
			ft_error(UNSET_INVALID, arg->pa_argument[idx], true);
			status = 1;
		}
		else
			ft_env_delete(arg->env, ft_strdup(arg->pa_argument[idx]));
	}
	if (is_parent == false)
		exit(status);
	g_exit = status;
}
