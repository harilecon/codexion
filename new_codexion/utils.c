/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 18:59:38 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/20 06:28:39 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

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

int ft_strlen(char* s)
	{
		int	i;

		i = 0;
		while(s[i])
			i++;
		return (i);
	}

void ft_sleep(int duration)
{
	unsigned long long	now_nanosecond;
	unsigned long long	time_goal;
	unsigned long long	remaining;
	struct timespec		time_now;
	
	
	clock_gettime(CLOCK_MONOTONIC, &time_now);

	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	time_goal = now_nanosecond + ((unsigned long long)duration)*1000000ULL;

	while (now_nanosecond < time_goal)
	{
		remaining = time_goal - now_nanosecond;
		if (remaining > 2000000ULL)
			usleep(1000);
		else if (remaining > 100000ULL)
			usleep(remaining / 1000ULL - 50);
		else
			usleep(1);
		clock_gettime(CLOCK_MONOTONIC, &time_now);
		now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;
	}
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
	
	value[0] = &config->nb_coders;
	value[1] = &config->time_burnout;
	value[2] = &config->time_compile;
	value[3] = &config->time_debug;
	value[4] = &config->time_refactor;
	value[5] = &config->nb_compiles;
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
	config->all_is_ok = 1;
	return config;
}

