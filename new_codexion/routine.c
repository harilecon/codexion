/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 19:03:24 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/20 06:19:55 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void take_dongle(void)
{
	return;
}

void release_dongle()
{
	
}

void compile(int id, t_config *config)
{
	unsigned long long now_nanosecond;
	unsigned long long time;
	struct timespec time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	time = now_nanosecond - config->start_time;
	
	printf("%llu %d  is compiling\n", time, id);
}

void refactor(int id, t_config *config)
{
	unsigned long long now_nanosecond;
	unsigned long long time;
	struct timespec time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	time = now_nanosecond - config->start_time;
	
	printf("%llu %d is refactoring\n", time, id);
}

void debug(int id, t_config *config)
{
	unsigned long long now_nanosecond;
	unsigned long long time;
	struct timespec time_now;

	clock_gettime(CLOCK_MONOTONIC, &time_now);
	now_nanosecond =(unsigned long long)time_now.tv_sec * 1000000000ULL + (unsigned long long)time_now.tv_nsec;

	time = now_nanosecond - config->start_time;
	
	printf("%llu %d is debugging\n", time, id);
}


// void *coder_routine(void *args)
// {
	
// 	return (NULL);
// }
