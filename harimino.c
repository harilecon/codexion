#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct 
{
		unsigned long long		time_start;
		pthread_mutex_t	key;
		int				turn;
		int				sold;
		char			*name;
}		t_data;

void change_name(t_data *data)
{
	if (data->turn == 0)
		data->name = "00";
	else if (data->turn == 1)
		data->name = "01";
	else if (data->turn == 2)
		data->name = "02";
	else if (data->turn == 3)
		data->name = "03";
	else
		data->name = "nice play kiddo";
	}

void *check_money(void *args)
{
	t_data *data;
	data = (t_data *)args;

	pthread_mutex_lock(&data->key);

	change_name(data);
	usleep(1000000);
	struct	timespec time_now;
	unsigned long long time;
	clock_gettime(CLOCK_MONOTONIC, &time_now);
	time = time_now.tv_sec * 1000ULL + (time_now.tv_nsec / 1000000ULL);
	printf("i took some money in turn\nnumber \033[33m%d\033[0m\n", data->turn);
	data->sold -= 2;
	printf("time: \033[33m%lld\033[0m\n", time - data->time_start);
	printf("name:\033[33m%s\033[0m\n", data->name);
	printf("sold:\033[33m$%d\033[0m\n", data->sold);
	data->turn += 1;

	pthread_mutex_unlock(&data->key);

	return (NULL);
}

t_data *put_data(t_data *data, char *name, int sold)
{
	struct timespec time_now;
	
	data->name = name;
	data->sold = sold;
	data->turn = 0;
	pthread_mutex_init(&data->key, NULL);
	clock_gettime(CLOCK_MONOTONIC, &time_now);

	data->time_start = time_now.tv_sec * 1000ULL + (time_now.tv_nsec / 1000000ULL);
	

	return data;
}

int main(void)
{
	pthread_t	t0;
	pthread_t	t1;
	pthread_t	t2;
	pthread_t	t3;
	t_data		data;

	data = *put_data(&data, "Foo", 42);
	pthread_create(&t0, NULL, check_money, &data);
	pthread_create(&t1, NULL, check_money, &data);
	pthread_create(&t2, NULL, check_money, &data);
	pthread_create(&t3, NULL, check_money, &data);
	printf("this is my test\n");
	pthread_join(t0, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	pthread_join(t3, NULL);

	pthread_mutex_destroy(&data.key);
    return (0);
}