/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kanghyki <kanghyki@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/24 02:35:28 by kanghyki          #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static void	ft_execute_export_print_env(t_env *root_node);
static int	ft_export_key(t_env_root *env, char *str);

void	ft_execute_export(t_argument *arg, int is_parent)
{
	int	idx;
	int	status;

	status = 0;
	if (arg->pa_argument[1] == NULL)
		ft_execute_export_print_env(arg->env->root);
	idx = 0;
	while (arg->pa_argument[++idx] != NULL)
		if (ft_export_key(arg->env, arg->pa_argument[idx]) != 0)
			status = 1;
	if (is_parent == false)
		exit(status);
	g_exit = status;
}

static int	ft_export_key(t_env_root *env, char *str)
{
	if (ft_is_valid_key(str) == false)
	{
		ft_error(EXPORT_INVALID, str, true);
		return (1);
	}
	if (ft_is_dictionary(str) == true)
		ft_env_insert(env, ft_extract_key_from_str(str), \
				ft_extract_value_from_str(str));
	return (0);
}

static void	ft_execute_export_print_env(t_env *root_node)
{
	if (root_node == NULL)
		return ;
	ft_execute_export_print_env(root_node->left);
	printf("declare -x %s=\"%s\"\n", root_node->pa_key, root_node->pa_value);
	ft_execute_export_print_env(root_node->right);
}
