#include <stdio.h>
#include <pthread.h>
#include <unistd.h>


typedef struct	s_data
{
	int				data;
	int				id;
	pthread_mutex_t	lock;
	pthread_cond_t	condition;
	pthread_cond_t	cond_sched;
}				t_data;

void *arbuter(void *arg)
{
	t_data	*data;
	int		id;

	data = (t_data *)arg;
			data->id = 0;
	while(1)
	{
		pthread_mutex_lock(&data->lock);
		id = data->data%4;
		// printf("%d\n", id);
		if (id == 0)
			data->id = 0;
		else if(id == 1)
			data->id = 1;
		else if(id == 2)
			data->id = 2;
		else if(id == 3)
			data->id = 3;
		pthread_cond_broadcast(&data->condition);
		pthread_cond_wait(&data->condition, &data->lock);
		pthread_mutex_unlock(&data->lock);
	}
}

void *ping00(void *args)
{
	t_data *data;

	data = (t_data *)args;
	
	pthread_mutex_lock(&data->lock);
	while(1)
	{
		while(data->id != 0)
			pthread_cond_wait(&data->condition, &data->lock);

		printf("ping00 p0\n");
		// sleep(1);
		data->data++;

		pthread_cond_broadcast(&data->condition);
		pthread_cond_wait(&data->condition, &data->lock);
	}
	pthread_mutex_unlock(&data->lock);
	return (NULL);
}

void *ping01(void *args)
{
	t_data *data;

	data = (t_data *)args;
	
	pthread_mutex_lock(&data->lock);
	while(1)
	{
		while(data->id != 2)
			pthread_cond_wait(&data->condition, &data->lock);

		printf("ping01 p2\n");
		// sleep(1);
		data->data++;

		pthread_cond_broadcast(&data->condition);
		pthread_cond_wait(&data->condition, &data->lock);
	}
	pthread_mutex_unlock(&data->lock);
	return (NULL);
}


void *pong00(void *args)
{
	t_data *data;

	data = (t_data *)args;
	
	pthread_mutex_lock(&data->lock);
	while(1)
	{
		while(data->id != 1)
			pthread_cond_wait(&data->condition, &data->lock);

		printf("pong00 p1\n");
		// sleep(1);
		data->data++;

		pthread_cond_broadcast(&data->condition);
		pthread_cond_wait(&data->condition, &data->lock);
	}
	pthread_mutex_unlock(&data->lock);
	return (NULL);
}


void *pong01(void *args)
{
	t_data *data;

	data = (t_data *)args;
	
	pthread_mutex_lock(&data->lock);
	while(1)
	{
		while(data->id != 3)
			pthread_cond_wait(&data->condition, &data->lock);

		printf("pong01 p3\n");
		// sleep(1);
		data->data++;

		pthread_cond_broadcast(&data->condition);
		pthread_cond_wait(&data->condition, &data->lock);
	}
	pthread_mutex_unlock(&data->lock);
	return (NULL);
}

int main(void)
{
	t_data data;
	pthread_t	player00;
	pthread_t	player01;
	pthread_t	player02;
	pthread_t	player03;
	pthread_t	arbiter;
	
	data.data = 0;
	data.id = 0;
	pthread_cond_init(&data.condition, NULL);
	pthread_cond_init(&data.cond_sched, NULL);
	pthread_mutex_init(&data.lock, NULL);
	
	pthread_create(&arbiter, NULL, arbuter, &data);
	pthread_create(&player00, NULL, ping00, &data);
	pthread_create(&player01, NULL, pong00, &data);
	pthread_create(&player02, NULL, ping01, &data);
	pthread_create(&player03, NULL, pong01, &data);

	pthread_join(arbiter, NULL);
	pthread_join(player00, NULL);
	pthread_join(player01, NULL);
	pthread_join(player02, NULL);
	pthread_join(player03, NULL);
	pthread_mutex_destroy(&data.lock);
	pthread_cond_destroy(&data.condition);
	pthread_cond_destroy(&data.cond_sched);
	return (0);
}