/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-moha <mel-moha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:56:37 by mel-moha          #+#    #+#             */
/*   Updated: 2025/07/21 09:56:37 by mel-moha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*build_full_path(char *dir, char *cmd)
{
	char	*temp;
	char	*full_path;

	temp = ft_strjoin(dir, "/");
	if (!temp)
		return (NULL);
	full_path = ft_strjoin(temp, cmd);
	free(temp);
	return (full_path);
}

char	*check_command_path(char **envp, char *command)
{
	char	*path_env;
	char	**all_paths;
	char	*full_path;
	int		i;

	path_env = find_path_env(envp);
	if (!path_env)
		return (NULL);
	all_paths = ft_split(path_env, ':');
	if (!all_paths)
		return (NULL);
	i = 0;
	while (all_paths[i])
	{
		full_path = build_full_path(all_paths[i], command);
		if (access(full_path, F_OK) == 0)
		{
			free_split_array(all_paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_split_array(all_paths);
	return (NULL);
}

void	run_command(char *argv, char **envp)
{
	char	**cmd;
	char	*path;

	cmd = ft_split(argv, ' ');
	if (!cmd || !cmd[0])
		exit_with_error("command not found\n", cmd, NULL, 1);
	path = check_command_path(envp, cmd[0]);
	if (!path)
		exit_with_error("command not found\n", cmd, NULL, 1);
	if (execve(path, cmd, envp) == -1)
	{
		free(path);
		exit_with_error("execve failed\n", cmd, NULL, 1);
	}
}

void	child_process_work(char **argv, char **envp, int *fd)
{
	int	filed;

	close(fd[0]);
	filed = open(argv[1], O_RDONLY);
	if (filed == -1)
	{
		close(fd[1]);
		perror("Error opening input file");
		exit(1);
	}
	if (dup2(filed, STDIN_FILENO) == -1
		|| dup2(fd[1], STDOUT_FILENO) == -1)
	{
		close(filed);
		close(fd[1]);
		perror("dup2 failed");
		exit(1);
	}
	close(filed);
	close(fd[1]);
	run_command(argv[2], envp);
}

void	parent_process_work(char **argv, char **envp, int *fd)
{
	int	filed;

	close(fd[1]);
	filed = open(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0777);
	if (filed == -1)
	{
		close(fd[0]);
		perror("Error opening output file");
		exit(1);
	}
	if (dup2(fd[0], STDIN_FILENO) == -1
		|| dup2(filed, STDOUT_FILENO) == -1)
	{
		close(filed);
		close(fd[0]);
		perror("dup2 failed");
		exit(1);
	}
	close(filed);
	close(fd[0]);
	run_command(argv[3], envp);
}
