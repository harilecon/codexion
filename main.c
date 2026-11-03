#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codexion.h"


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

	return config;
}

int main(int argc, char **argv)
{
	t_input_config *config;

	config = validate_input(argc, argv);
	if (config == NULL)
	{
		printf("error\n");
		return 0;
	}
	printf("number_of_coders = %d\n", config->number_of_coders);
	printf("time_to_burnout = %d\n", config->time_to_burnout);
	printf("time_to_compile = %d\n", config->time_to_compile);
	printf("time_to_debug = %d\n", config->time_to_debug);
	printf("time_to_refactor = %d\n", config->time_to_refactor);
	printf("number_of_compiles_required = %d\n", config->number_of_compiles_required);
	printf("dongle_cooldown = %d\n", config->dongle_cooldown);
	printf("scheduler = %s\n", config->scheduler);

	free(config);
	return 0;
}