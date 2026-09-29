#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codexion.h"


InputConfig *validate_input(int argc, char **argv)
{
	int			i;
	int			*value[8];
	char 		*s;
	InputConfig	*config;


	config = malloc(sizeof(InputConfig));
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
	InputConfig *config;

	config = validate_input(argc, argv);
		// if (config == NULL)
		// 	printf("error\n");
		// 	return -1;
	
	printf("%s\n", config->number_of_coders);
	printf("%s\n", config->time_to_burnout);
	printf("%s\n", config->time_to_compile);
	printf("%s\n", config->time_to_debug);
	printf("%s\n", config->time_to_refactor);
	printf("%s\n", config->number_of_compiles_required);
	printf("%s\n", config->dongle_cooldown);
	printf("%s\n", config->scheduler);

	free(config);
	return 0;
}