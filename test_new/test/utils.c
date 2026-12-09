/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:34 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/09 03:11:43 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_isdigit(char *s)
{
	int	i;

	if (!s || !s[0])
		return (0);
	i = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	if (!s1 || !s2)
		return (s1 != s2);
	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

unsigned long long	get_time(void)
{
	struct timespec	time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	return ((unsigned long long)time_now.tv_sec * 1000000000ULL
		+ (unsigned long long)time_now.tv_nsec);
}

void	ft_usleep(unsigned long long remaining)
{
	if (remaining > 2000000ULL)
		usleep(1000);
	else if (remaining > 100000ULL)
		usleep(remaining / 1000ULL - 50);
	else
		usleep(1);
}
