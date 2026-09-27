/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 15:01:14 by tsitoand          #+#    #+#             */
/*   Updated: 2026/09/27 19:10:09 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "codexion.h"



typedef struct{
	int		number_of_coders;
	int		time_to_burnout;
	int		time_to_compile;
	int		time_to_debug;
	int		time_to_refactor;
	int		number_of_compiles_required;
	int		dongle_cooldown;
	char*	scheduler;
	
}  Data;


Data* parcing(int argc, char** argv)
{
	Data*	data;

	printf("%d\n",ft_strcmp("2147483647", 0));
	return NULL;
}



	
	
	// data->dongle_cooldown = 0;
	// data->number_of_coders = 0;
	// data->scheduler = "harimino";
	// data->time_to_burnout = 0;
	// data->time_to_compile = 0;
	// data->time_to_debug = 0;
	// data->time_to_burnout = 0;
	// data->number_of_compiles_required = 0;
// }


int	main(int argc, char **argv)
{
	Data* data;
	
	data = parcing(argc, argv);
	if (data == NULL)
	{
		write(1, "Parameter is not ok\n", 20);
		return (-1);
	}
	write(1, "ok\n", 3);
	printf("time to refactor %d\n", data->time_to_refactor);
	printf("time debug %d\n", data->time_to_debug);
	printf("burnout %d\n", data->time_to_burnout);
	printf("number of coder %d\n",data->number_of_coders);
	printf("cooldown %d\n", data->dongle_cooldown);
	printf("max compile %d\n", data->time_to_compile);
	printf("name %s\n", data->scheduler);
	free(data);
		
	return (0);
}
