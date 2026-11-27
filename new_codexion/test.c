#include <stdio.h>
#include <pthread.h>
#include <unistd.h>



typedef struct	s_conf
{
	int	data;
	int	i;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
}				t_conf;

void *routine_00(void *args)
{
	t_conf *conf;

	conf  = (t_conf *)args;
	while(conf->i < 10)
	{
		pthread_mutex_lock(&conf->lock);
		while(conf->i < 3)
		{
			printf("j'attend\n");
			pthread_cond_wait(&conf->cond, &conf->lock);
			pthread_cond_signal(&conf->cond);
		}

		printf("i see you <@:-) \033[38;5;94m%d\033[0m\n", conf->i);
		sleep(1);
		conf->i--;
	}
	pthread_mutex_unlock(&conf->lock);
	return (NULL);
}
void *routine_01(void *args)
{
	t_conf *conf;

	conf  = (t_conf *)args;

	while(conf->i < 10)
	{
		pthread_mutex_lock(&conf->lock);


		while(conf->i < 3)
		{
			printf("moi aussi\n");
			pthread_cond_wait(&conf->cond, &conf->lock);
			pthread_cond_signal(&conf->cond);
		}
		printf("no you don't :) \033[38;5;94m%d\033[0m\n", conf->i);
		sleep(1);
		conf->i++;
	}
	pthread_mutex_unlock(&conf->lock);
	return (NULL);
}


int main(void)
{
	pthread_t	t0;
	pthread_t	t1;
	t_conf conf;

	pthread_mutex_init(&conf.lock, NULL);
	conf.data = 0;
	conf.i = 0;

	printf("\033[0;33m##########\033[0m\n");
	pthread_create(&t0, NULL, routine_00, &conf);
	pthread_create(&t1, NULL, routine_01, &conf);

	pthread_join(t0, NULL);
	pthread_join(t1, NULL);
	printf("\033[0;33m==========\033[0m\n");
	return (0);
}