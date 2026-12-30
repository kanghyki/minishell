/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kanghyki <kanghyki@student.42seoul.kr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/14 21:48:20 by kanghyki          #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

static bool	ft_has_child(void);

void	ft_sig_for_child(int sig)
{
	(void)sig;
	exit(1);
}

void	ft_sigint(int sig)
{
	(void)sig;
	if (ft_has_child() == false)
	{
		g_exit = 130;
		rl_replace_line("", 0);
		printf("\n");
		rl_on_new_line();
		rl_redisplay();
	}
	else
		printf("\n");
}

void	ft_sigquit(int sig)
{
	if (ft_has_child() == false)
	{
		rl_on_new_line();
		rl_redisplay();
	}
	else
		printf("Quit: %d\n", sig);
}

/* WNOWAIT: ft_wait_child() still has to collect the exit status */
static bool	ft_has_child(void)
{
	siginfo_t	info;

	return (waitid(P_ALL, 0, &info, WEXITED | WNOHANG | WNOWAIT) == 0);
}
