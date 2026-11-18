#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codexion.h"
#include <unistd.h>


t_input_config *validate_input(int argc, char **argv)
{
	int			i;
	int			*value[8];
	char 		*s;
	t_input_config	*config;
	
	
	config = malloc(sizeof(t_input_config));
	if (!config)
	return NULL;
	
	value[0] = &config->number_of_coders;
	value[1] = &config->time_to_burnout;
	value[2] = &config->time_to_compile;
	value[3] = &config->time_to_debug;
	value[4] = &config->time_to_refactor;
	value[5] = &config->number_of_compiles_required;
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


int main(int argc, char **argv)
{
	t_input_config	*config;
	
	config = validate_input(argc, argv);
	if (config == NULL)
	{
		printf("error\n");
		return 0;
	}

	t_data *data;
	pthread_t *coder;
	pthread_t sheduler;
	t_dongle *dongle;
	t_args *thread_args;
	int			i;

	i = 0;
	coder = NULL;
	dongle = NULL;
	data = NULL;
	thread_args = NULL;

	dongle = malloc(sizeof(t_dongle) * config->number_of_coders);
	coder = malloc(sizeof(pthread_t) * config->number_of_coders);
	data = malloc(sizeof(t_data) * config->number_of_coders);
	thread_args = malloc(sizeof(t_args) * config->number_of_coders);

	if (!coder || !dongle || !data || !thread_args)
	{
		printf("error creating coder or dongle\n");
		free(dongle);
		free(coder);
		free(data);
		free(thread_args);
		free(config);
		return (-1);
	}
	while (i < config->number_of_coders)
	{
		dongle[i].id = i;
		dongle[i].is_taken = 0;
		dongle[i].time_to_clean = 0ULL;

		pthread_mutex_init(&dongle[i].lock, NULL);
		initiat_data(&data[i]);
		data[i].id = i;
		thread_args[i].config = config;
		thread_args[i].data = &data[i];
		thread_args[i].dongle = dongle;
		thread_args[i].id = i;
		i++;
	}

	t_heap	*schead;
	schead = NULL;
	i = 0;

	// pthread_create(&sheduler, NULL, sheduler_routine, &args);

	while (i < config->number_of_coders)
	{
		t_heap *node;

		node = create_node(i);
		append_node(&schead, node);
		thread_args[i].head_node = node;
		if (pthread_create(&coder[i], NULL, ft_routine, &thread_args[i]) != 0)
		{
			printf("error creating coder %d\n", i);
			config->all_is_ok = 0;
		}
		i++;
	}
	// printf("\033[0;31m#alert : finish creation\033[0m\n");
	// print_heap(sched);
	i = 0;
	while (i < config->number_of_coders)
	{
		pthread_join(coder[i], NULL);
		i++;
	}
	// pthread_join(&sheduler, NULL);


	i = 0;
	while (i < config->number_of_coders)
	{
		pthread_mutex_destroy(&dongle[i].lock);
		i++;
	}
	i = 0;
	while (i < config->number_of_coders)
	{
		pthread_mutex_destroy(&data[i].key);
		i++;
	}
	free_heap(schead);
	free(dongle);
	free(coder);
	free(data);
	free(thread_args);
	free(config);
	return 0;
}