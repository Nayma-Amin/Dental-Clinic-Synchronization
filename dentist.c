#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <time.h>

sem_t p1;
sem_t p2;
sem_t p3;
pthread_mutex_t mutex;
int limit_P = 0, a = 0, count = 0, total_C = 0, flag = 0;

void *Patients(void *arg)
{
    sem_wait(&p1);
    int n = (int)(intptr_t)arg;

    pthread_mutex_lock(&mutex);
    if (count >= total_C)
    {
        printf("\nAs there is no empty chair available, patient %d leaves the clinic.\n", n);
        pthread_mutex_unlock(&mutex);
        pthread_exit(NULL);
    }

    if (count != 0)
    {
        printf("Patient %d is waiting for treatment in an empty chair...\n", n);
    }

    count++;
    pthread_mutex_unlock(&mutex);
    sem_wait(&p2);

    flag++;
    sleep(1);

    if (flag == 1)
    {
        printf("\n\nPatient %d wakes up the dentist to get treatment...\n", n);
    }

    a = n;
    sem_post(&p3);
    return NULL;
}

void *Dentist(void *arg)
{
    while (true)
    {
        if (limit_P)
        {
            printf("\nThe dentist terminates after treating all the patients.\n");
            break;
        }
        sem_wait(&p3);
        printf("\nThe dentist is treating patient '%d'...\n", a);
        printf("Patient %d has been treated successfully.\n", a);
        printf("Patient %d is leaving after receiving treatment.\n", a);
        sem_post(&p2);
    }
    return NULL;
}

int main()
{
    pthread_t DENTIST, *arr_PATIENTS;
    int P, C;

    printf("\n\n'*'*'*'*' WELCOME TO OUR DENTAL CLINIC '*'*'*'\n\n");
    printf("Number of TOTAL patients: ");
    scanf("%d", &P);
    printf("Number of EMPTY chairs: ");
    scanf("%d", &C);
    printf("\n");

    total_C = C;
    sem_init(&p1, 0, P);
    sem_init(&p2, 0, 1);
    sem_init(&p3, 0, 0);
    pthread_mutex_init(&mutex, 0);

    if (P == 0)
    {
        printf("Dentist is sleeping\n");
    }

    arr_PATIENTS = (pthread_t *)malloc(P * sizeof(pthread_t));
    pthread_create(&DENTIST, NULL, Dentist, NULL);

    for (int i = 0; i < P; i++)
    {
        pthread_create(&arr_PATIENTS[i], NULL, Patients, (void *)(intptr_t)(i + 1));
    }

    for (int i = 0; i < P; i++)
    {
        pthread_join(arr_PATIENTS[i], NULL);
    }

    limit_P = 1;
    sem_post(&p3);

    pthread_join(DENTIST, NULL);
    pthread_mutex_destroy(&mutex);
    sem_destroy(&p1);
    sem_destroy(&p2);
    sem_destroy(&p3);

    free(arr_PATIENTS);
    return 0;
}