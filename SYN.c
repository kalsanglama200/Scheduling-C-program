#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>

pthread_mutex_t lock;

int patientData = 0;
int blockingEvents = 0;
double totalWait = 0;

void* sensor(void* arg) {
    char* name = (char*)arg;

    for(int i = 0; i < 5; i++) {

        struct timeval start, end;
        gettimeofday(&start, NULL);

        if(pthread_mutex_trylock(&lock) != 0) {
            blockingEvents++;
            pthread_mutex_lock(&lock);
        }

        gettimeofday(&end, NULL);
        double waitTime =
            (end.tv_sec - start.tv_sec) * 1e6 +
            (end.tv_usec - start.tv_usec);

        totalWait += waitTime;

        patientData++;
        printf("%s updated patient data: %d\n", name, patientData);

        pthread_mutex_unlock(&lock);
        sleep(1);
    }

    return NULL;
}

void* alertSystem(void* arg) {
    for(int i = 0; i < 5; i++) {

        pthread_mutex_lock(&lock);
        printf("ALERT SYSTEM reading patient data: %d\n", patientData);
        pthread_mutex_unlock(&lock);

        sleep(2);
    }
    return NULL;
}

int main() {

    pthread_t ecg, oxygen, bp, alert;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&ecg, NULL, sensor, "ECG");
    pthread_create(&oxygen, NULL, sensor, "OXYGEN");
    pthread_create(&bp, NULL, sensor, "BP");
    pthread_create(&alert, NULL, alertSystem, NULL);

    pthread_join(ecg, NULL);
    pthread_join(oxygen, NULL);
    pthread_join(bp, NULL);
    pthread_join(alert, NULL);

    printf("\n=== Synchronization Performance Analysis ===\n");
    printf("Total Blocking Events: %d\n", blockingEvents);
    printf("Average Lock Wait Time: %.2f microseconds\n",
           totalWait / 15);

    pthread_mutex_destroy(&lock);
    return 0;
}
