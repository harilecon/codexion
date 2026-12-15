/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:34 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 14:54:20 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	skip(char *s)
{
	int	i;

	i = 0;
	while (s[i] == ' ')
		i++;
	if (s[i] == '+')
		i++;
	return (i);
}

int	int_validator(char *s)
{
	int				i;
	unsigned long	number;

	if (!s)
		return (-1);
	i = skip(s);
	if (!s[i])
		return (-1);
	number = 0;
	while (s[i])
	{
		if (!ft_isdigit(s + i))
			return (-1);
		number = number * 10 + (unsigned long)(s[i] - '0');
		if (number > INT_MAX)
			return (-1);
		i++;
	}
	if (i == 0)
		return (-1);
	return (1);
}

static int	set_scheduler(t_config *config, char *s)
{
	if (ft_strcmp(s, "fifo") == 0)
		config->scheduler = "fifo";
	else if (ft_strcmp(s, "edf") == 0)
		config->scheduler = "edf";
	else
		return (0);
	return (1);
}

t_config	*validate_input(int argc, char **argv)
{
	t_config	*config;

	if (argc != 9)
	{
		return (NULL);
	}
	config = malloc(sizeof(t_config));
	if (!config)
		return (NULL);
	if (!fill_config(config, argv) || !set_scheduler(config, argv[8]))
	{
		free(config);
		return (NULL);
	}
	return (config);
}
