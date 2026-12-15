/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 07:44:35 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 07:47:25 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	while_loop(char **argv, int **value)
{
	int	i;
	char	*end;
	long	number;

	i = 0;
	while (i < 7)
	{
		if (int_validator(argv[i + 1]) < 0)
			return (0);
		errno = 0;
		number = strtol(argv[i + 1] + skip(argv[i + 1]), &end, 10);
		if (errno != 0 || end == argv[i + 1] + skip(argv[i + 1])
			|| *end != '\0' || number < 0 || number > INT_MAX)
			return (0);
		*value[i] = (int)number;
		i++;
	}
	return (1);
}

int	fill_config(t_config *config, char **argv)
{
	int	*value[7];

	value[0] = &config->number_coders;
	value[1] = &config->time_burnout;
	value[2] = &config->time_compile;
	value[3] = &config->time_debug;
	value[4] = &config->time_refactor;
	value[5] = &config->compiles_required;
	value[6] = &config->dongle_cooldown;
	if (while_loop(argv, value) == 0)
		return (0);
	return (config->number_coders > 0
		&& config->time_burnout >= 0
		&& config->time_compile >= 0
		&& config->time_debug >= 0
		&& config->time_refactor >= 0
		&& config->compiles_required >= 0
		&& config->dongle_cooldown >= 0);
}
