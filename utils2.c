/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-moha <mel-moha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:16:57 by mel-moha          #+#    #+#             */
/*   Updated: 2025/07/21 10:20:04 by mel-moha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_split(char **res, int j)
{
	if (!res)
		return ;
	while (j >= 0)
	{
		free(res[j]);
		j--;
	}
	free(res);
}

void	exit_with_error(char *msg, char **cmd, char *path, int code)
{
	write(2, msg, ft_strlen(msg));
	if (cmd)
		free_split_array(cmd);
	if (path)
		free(path);
	exit(code);
}
