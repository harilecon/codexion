/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:34 by tsitoand          #+#    #+#             */
/*   Updated: 2026/12/14 11:44:47 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void	ft_bzero(void *s, size_t n)
{
	unsigned char	*p;
	size_t			i;

	i = 0;
	p = s;
	while (i < n)
	{
		p[i] = 0;
		i++;
	}
}



void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;

	if ((size) && (nmemb > __SIZE_MAX__ / size))
		return (NULL);
	ptr = malloc(nmemb * size);
	if (!ptr)
		return (NULL);
	ft_bzero(ptr, nmemb * size);
	return (ptr);
}


int	int_validator(char *s)
{
	int	len;

	if (!ft_isdigit(s))
		return (-1);
	len = ft_strlen(s);
	if (len > 10)
		return (-1);
	if (len == 10 && ft_strcmp(s, "2147483647") > 0)
		return (-1);
	return (1);
}

static int	fill_config(t_config *config, char **argv)
{
	int	*value[7];
	int	i;

	value[0] = &config->number_coders;
	value[1] = &config->time_burnout;
	value[2] = &config->time_compile;
	value[3] = &config->time_debug;
	value[4] = &config->time_refactor;
	value[5] = &config->compiles_required;
	value[6] = &config->dongle_cooldown;
	i = 0;
	while (i < 7)
	{
		if (int_validator(argv[i + 1]) < 0)
			return (0);
		*value[i] = atoi(argv[i + 1]);
		i++;
	}
	return (config->number_coders > 0);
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
	config = ft_calloc(1, sizeof(t_config));
	if (!config)
		return (NULL);
	if (!fill_config(config, argv) || !set_scheduler(config, argv[8]))
	{
		free(config);
		return (NULL);
	}
	return (config);
}
