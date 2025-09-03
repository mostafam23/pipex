/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mel-moha <mel-moha@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 09:56:17 by mel-moha          #+#    #+#             */
/*   Updated: 2025/07/21 09:56:17 by mel-moha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	count_words(char *str, char sep)
{
	int	i;
	int	count;

	if (!str)
		return (0);
	i = 0;
	count = 0;
	while (str[i] == sep)
		i++;
	while (str[i])
	{
		count++;
		while (str[i] && str[i] != sep)
			i++;
		while (str[i] && str[i] == sep)
			i++;
	}
	return (count);
}

static int	word_length(char *str, int i, char sep)
{
	int	len;

	len = 0;
	while (str[i] && str[i] != sep)
	{
		len++;
		i++;
	}
	return (len);
}

static char	*ft_substr(char *str, int *i, char sep)
{
	int		len;
	char	*res;
	int		j;

	len = word_length(str, *i, sep);
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (NULL);
	j = 0;
	while (str[*i] && str[*i] != sep)
	{
		res[j++] = str[*i];
		(*i)++;
	}
	res[j] = '\0';
	return (res);
}

static int	skip_separators(char *str, int i, char sep)
{
	while (str[i] && str[i] == sep)
		i++;
	return (i);
}

char	**ft_split(char *str, char sep)
{
	int		i;
	char	**res;
	int		len;
	int		j;

	if (!str)
		return (NULL);
	i = 0;
	j = 0;
	len = count_words(str, sep);
	res = malloc(sizeof(char *) * (len + 1));
	if (!res)
		return (NULL);
	i = skip_separators(str, i, sep);
	while (str[i])
	{
		res[j] = ft_substr(str, &i, sep);
		if (!res[j])
			return (free_split(res, j - 1), NULL);
		i = skip_separators(str, i, sep);
		j++;
	}
	res[j] = NULL;
	return (res);
}
