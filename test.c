#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main(void)
{
    struct timespec start;
    struct timespec end;
    
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    usleep(100000);
    
    clock_gettime(CLOCK_MONOTONIC, &end);

    long seconds = end.tv_sec - start.tv_sec;
    long nanoseconds = end.tv_nsec - start.tv_nsec;
    
    double elapsed_ms = (seconds * 1000.0) + (nanoseconds / 1000000.0);

    printf("Temps écoulé : %.2f ms\n", elapsed_ms);
    
    return (0);
}