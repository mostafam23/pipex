/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-moha <mel-moha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:56:25 by mel-moha          #+#    #+#             */
/*   Updated: 2025/07/21 09:56:25 by mel-moha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char *argv[], char *envp[])
{
	int		fd[2];
	pid_t	pid1;

	if (argc != 5)
	{
		write(2, "./pipex infile cmd cmd outfile\n", 32);
		return (1);
	}
	if (pipe(fd) == -1)
	{
		write(2, "pipe failed\n", 12);
		return (1);
	}
	pid1 = fork();
	if (pid1 == -1)
	{
		write(2, "fork failed\n", 12);
		return (1);
	}
	if (pid1 == 0)
		child_process_work(argv, envp, fd);
	waitpid(pid1, NULL, 0);
	parent_process_work(argv, envp, fd);
	return (0);
}
