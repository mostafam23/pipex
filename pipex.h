/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-moha <mel-moha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:56:44 by mel-moha          #+#    #+#             */
/*   Updated: 2025/07/21 09:56:44 by mel-moha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <stdio.h>
# include <fcntl.h>
# include <sys/wait.h>

char	**ft_split(char *str, char sep);
void	parent_process_work(char **argv, char **envp, int *fd);
void	child_process_work(char **argv, char **envp, int *fd);
void	run_command(char *argv, char **envp);
char	*check_command_path(char **envp, char *command);
int		ft_strncmp(const char *s1, const char *s2, int n);
char	*ft_strjoin(char *s1, char *s2);
int		ft_strlen(char *str);
char	*find_path_env(char **envp);
void	free_split_array(char **array);
void	free_split(char **res, int j);
void	exit_with_error(char *msg, char **cmd, char *path, int code);

#endif