#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>

typedef struct 
{
    int money;
    int count;
    int time;
    struct timeval start_time;
    pthread_mutex_t lock;

} t_data;



void *take_money(void *arg)
{
    t_data *data;
    data = (t_data *)arg;
    struct  timeval end;
    

    pthread_mutex_lock(&data->lock);
    usleep(10000000);
    gettimeofday(&end, NULL);
    
    data->money -= 2;
    data->count += 1;

    printf("wast %ld\n", end.tv_usec - data->start_time.tv_usec);
    printf("took 2\nactuall value = %d\n", data->money);
    printf("change %d\n\n\n", data->count);
    pthread_mutex_unlock(&data->lock);

    return (NULL);
}


int main(void)
{
    t_data  data;
    pthread_t t0;
    pthread_t t1;
    data.count = 0;
    data.money = 42;
    gettimeofday(&data.start_time, NULL);
    
    pthread_mutex_init(&data.lock, NULL);
    pthread_create(&t0, NULL, take_money, &data);
    pthread_create(&t1, NULL, take_money, &data);

    
    pthread_join(t0, NULL);
    pthread_join(t1, NULL);
    pthread_mutex_destroy(&data.lock);
    return (0);
}