/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 08:25:34 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/29 10:57:18 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


int ft_strlen(char* s)
{
	int	i;

	i = 0;
	while(s[i])
		i++;
	return (i);
}


int ft_isdigit(char *s)
{
	int i;

	i = 0;
	while (s[i])
	{
		if (s[i] < 48 || s[i] > 57)
		return 0;
		i++;
	}
	return 1;
}


int	ft_strcmp(char* s1, char* s2)
{
	int	i;

	i = 0;
	if (s1 && !s2)
		return (s1[i]);
	else if (!s1 && s2)
		return (s2[i]);
	else if(!s1 && !s2)
		return 0;
	else if (s1 && s2)
	{
		while (s1[i] && s2[i] && s1[i] == s2[i])
			i++;
	}
	return s1[i] - s2[i];
}

int int_validator(char* s)
{
	int len;

	len = ft_strlen(s);
	if(len < 10)
	{
		if (ft_isdigit(s))
			return 1;
		}
		else if (len == 10)
		{
			if (ft_strcmp("2147483647", s) >= 0)
			return 1;
		}
		return (-1);
	}
	

t_config *validate_input(int argc, char **argv)
{
	int			i;
	int			*value[8];
	char 		*s;
	t_config	*config;
	
	
	config = malloc(sizeof(t_config));
	if (!config)
	return NULL;
	
	value[0] = &config->number_coders;
	value[1] = &config->time_burnout;
	value[2] = &config->time_compile;
	value[3] = &config->time_debug;
	value[4] = &config->time_refactor;
	value[5] = &config->compiles_required;
	value[6] = &config->dongle_cooldown;
	s = "./codexion {number_of_coders} {time_to_burnout} {time_to_compile} {time_to_debug} {time_to_refactor} {number_of_compiles_required} {dongle_cooldown} [fifo | edf]";
	i = 0;
	if (argc != 9)
	{
		printf("%s\n", s);
		free(config);
		return NULL;
	}
	while (i < 7)
	{
		if (int_validator(argv[i+1]) > 0)
		*value[i] = atoi(argv[i + 1]);
		else
		{
			free(config);
			return NULL;
		}
		i++;
	}

	if (ft_strcmp(argv[8], "fifo") == 0)
	config->scheduler = "fifo";
	else if (ft_strcmp(argv[8], "edf") == 0)
	config->scheduler = "edf";
	else
	{
		free(config);
		return NULL;
	}
	return config;
}
