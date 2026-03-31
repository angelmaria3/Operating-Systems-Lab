#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

int *numbers;
int count;
double mean, median, stdev;

void *cmean(void *arg)
{
    int sum = 0;
    for(int i = 0; i < count; i++)
        sum += numbers[i];

    mean = (double)sum / count;
    pthread_exit(0);
}

void *cmedian(void *arg)
{
    int temp;

    /* Sort in ascending order */
    for(int i = 0; i < count - 1; i++)
        for(int j = i + 1; j < count; j++)
            if(numbers[i] > numbers[j]) {
                temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }

    if(count % 2 == 0)
        median = (numbers[count/2 - 1] + numbers[count/2]) / 2.0;
    else
        median = numbers[count/2];

    pthread_exit(0);
}

void *cstddev(void *args)
{
    double sum = 0.0;
    for(int i = 0; i < count; i++)
        sum += pow(numbers[i] - mean, 2);

    stdev = sqrt(sum / count);
    pthread_exit(0);
}

int main(int argc, char *argv[])
{
    pthread_t tid1, tid2, tid3;

    if(argc < 2)
        return 1;

    count = argc - 1;
    numbers = malloc(count * sizeof(int));

    for(int i = 0; i < count; i++)
        numbers[i] = atoi(argv[i + 1]);

    pthread_create(&tid1, NULL, cmean, NULL);
    pthread_create(&tid2, NULL, cmedian, NULL);

    pthread_join(tid1, NULL);

    pthread_create(&tid3, NULL, cstddev, NULL);

    pthread_join(tid2, NULL);
    pthread_join(tid3, NULL);

    printf("Mean = %.2f\n", mean);
    printf("Median = %.2f\n", median);
    printf("Standard Deviation = %.2f\n", stdev);

    free(numbers);
    return 0;
}
