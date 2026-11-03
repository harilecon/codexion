#include <time.h>
#include "codexion.h"
#include <unistd.h>


void	compile(t_input_config *config, t_data *data)
{
	unsigned long long time_to_sleep;

	time_to_sleep = (unsigned long long)config->time_to_compile;
	usleep(time_to_sleep * 1000);
	printf("%llu %u is compiling",config->time_to_compile, data->id);
}


void	debug(t_input_config *config, t_data *data)
{
	unsigned long long time_to_sleep;

	time_to_sleep = (unsigned long long)config->time_to_debug;
	usleep(time_to_sleep * 1000);
	printf("%llu %u is debugging",config->time_to_debug, data->id);
}


void	refactor(t_input_config *config, t_data *data)
{
	unsigned long long time_to_sleep;

	time_to_sleep = (unsigned long long)config->time_to_refactor;
	usleep(time_to_sleep * 1000);
	printf("%llu %u is refactoring",config->time_to_refactor, data->id);
}

void ft_routine(t_input_config *config, t_data *data)
{
	compile(config, data);
	debug(config, data);
	refactor(config, data);
}