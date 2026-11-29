/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tsitoand <tsitoand@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 08:30:21 by tsitoand          #+#    #+#             */
/*   Updated: 2026/11/20 06:29:04 by tsitoand         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

t_dongle	*prepare_dongle(t_config *config)
{
	t_dongle	*dongle_ptr;
	int			i;

	i = 0;
	if (!config)
		return (NULL);

	dongle_ptr = NULL;

	dongle_ptr = malloc(sizeof(t_dongle) * config->nb_coders);
	if (!dongle_ptr)
		return (NULL);
	
	while(i < config->nb_coders)
	{
		if (i < config->nb_coders-1)
		{
			dongle_ptr[i].dongle_id = i;
			dongle_ptr[i].next_dongle = i + 1;
		}
		else
		{
			dongle_ptr[i].dongle_id = i;
			dongle_ptr[i].next_dongle = 0;
		}
		dongle_ptr[i].is_taken = 0;
		i++;
	}
	return (dongle_ptr);
}


int main(int argc, char **argv)
{
	t_config *config;

	config = validate_input(argc, argv);

	if (!config)
	{
		printf("\033[31merror\033[0m\n");
		free(config);
		return (-1);
	}
		printf("%d\n", config->nb_coders);
		// printf("%d\n", config->time_burnout);
		// printf("%d\n", config->time_compile);
		// printf("%d\n", config->time_debug);
		// printf("%d\n", config->time_refactor);
		// printf("%d\n", config->nb_compiles);
		// printf("%d\n", config->dongle_cooldown);
		// printf("%s\n", config->scheduler);

	t_dongle *dongle;
	dongle = prepare_dongle(config);

	for(int i = 0; i < config->nb_coders; i++)
	{
		printf("  id=%d\nnext=%d\ntake=%d\n\n\n",dongle[i].dongle_id, dongle[i].next_dongle, dongle[i].is_taken);
	}
	free(dongle);
	free(config);
	return (0);
}