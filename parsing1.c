/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 07:44:35 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/16 09:32:25 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	print_error(int i, char *s)
{
	if (i == 0)
		printf("codexion: \"%s\" is invalid as number_of_coders\n", s);
	else if (i == 1)
		printf("codexion: \"%s\" is invalid as time_to_burnout\n", s);
	else if (i == 2)
		printf("codexion: \"%s\" is invalid as time_to_compile\n", s);
	else if (i == 3)
		printf("codexion: \"%s\" is invalid as time_to_debug\n", s);
	else if (i == 4)
		printf("codexion: \"%s\" is invalid as time_to_refactor\n", s);
	else if (i == 5)
		printf("codexion: \"%s\" is invalid as \
number_of_compiles_required\n", s);
	else if (i == 6)
		printf("codexion: \"%s\" is invalid as dongle_cooldown\n", s);
	printf("Should be a positive integer\n");
}

static int	while_loop(char **argv, int **value)
{
	int	k;
	int	i;

	i = 0;
	while (i < 7)
	{
		if (int_validator(argv[i + 1]) < 0)
		{
			print_error(i, argv[i + 1]);
			return (0);
		}
		k = skip(argv[i + 1]);
		if (i > 0 && argv[i + 1][k] == '\0')
		{
			k--;
			argv[i + 1][k] = '0';
		}
		if (argv[i + 1][k])
			*value[i] = atoi(argv[i + 1] + k);
		else
			*value[i] = 0;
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
	return (config->number_coders > 0);
}
