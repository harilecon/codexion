/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:34 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/15 07:46:38 by tsitoand         ###   ########.fr       */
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
	while (s[i] == '0')
		i++;
	return (i);
}

int	int_validator(char *s)
{
	int	len;
	int	i;

	i = skip(s);
	if (i > 0 && s[i] == '\0')
	{
		i--;
		s[i] = '0';
	}
	if (!ft_isdigit(s + i))
		return (-1);
	len = ft_strlen(s + i);
	if (len > 10)
		return (-1);
	if (len == 10 && ft_strcmp(s + i, "2147483647") > 0)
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
		printf("./codexion {number_of_coders} {time_to_burnout} "
			"{time_to_compile} {time_to_debug} {time_to_refactor} "
			"{number_of_compiles_required} {dongle_cooldown} "
			"[fifo | edf]\n");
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
