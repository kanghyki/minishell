/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jokang <jokang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/15 17:57:29 by kanghyki          #+#    #+#             */
/*   Updated: 2026/12/30 14:28:13 by kanghyki         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

bool	ft_is_dictionary(char *str)
{
	while (*str != '\0')
	{
		if (*str == '=')
			return (1);
		++str;
	}
	return (0);
}

bool	ft_is_key_char(char c)
{
	return (ft_isalnum(c) != 0 || c == '_');
}

/* checks the KEY part of "KEY" or "KEY=VALUE" */
bool	ft_is_valid_key(char *str)
{
	if (ft_is_key_char(*str) == false || ft_isdigit(*str) != 0)
		return (false);
	while (ft_is_key_char(*str) == true)
		++str;
	return (*str == '\0' || *str == '=');
}

char	*ft_extract_key_from_str(char *str)
{
	char	*s_pos;

	s_pos = str;
	while (*str != '\0' && *str != '=')
		++str;
	return (ft_strndup(s_pos, str - s_pos));
}

char	*ft_extract_value_from_str(char *str)
{
	while (*str != '\0' && *str != '=')
		++str;
	++str;
	return (ft_strdup(str));
}
