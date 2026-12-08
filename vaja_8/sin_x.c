#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define err(mess) { fprintf(stderr,"Error: %s.\n", mess); exit(1); }

long Zs = 0;
long Ps = 0;
long Ps_MAX = 1e9;
long milestone = 1e8;

pthread_mutex_t mymutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t count_cv = PTHREAD_COND_INITIALIZER;

void *nit(void *arg) {

    int cycles = 1e6; 
    int Z;
    struct timespec myTime;
    clock_gettime(CLOCK_REALTIME,&myTime);
    unsigned int seed = myTime.tv_nsec;

    for (;;) {
        Z = 0;

        for (int i = 0; i < cycles; i++) {

            double x = ((double) rand_r(&seed) / RAND_MAX) * M_PI;
            double y = (double) rand_r(&seed) / RAND_MAX;

            if (y < sin(x))
                Z++;
        }

        pthread_mutex_lock(&mymutex);
        Zs += Z;
        Ps += cycles;

        pthread_cond_signal(&count_cv);

        if (Ps >= Ps_MAX) {
            pthread_mutex_unlock(&mymutex);
            return NULL;
        }
        pthread_mutex_unlock(&mymutex);
    }
}   

void main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Uporaba: %s <num_of_threads>\n", argv[0]);
        exit(1);
    }

    int N = atoi(argv[1]);

    pthread_t niti[N];

    struct timespec start, end;
    clock_gettime(CLOCK_REALTIME, &start);

    for (int i = 0; i < N; i++) {
        if (pthread_create(&niti[i], NULL, nit, NULL) != 0)
            err("pthread_create")
    }

    

    for (long i = milestone; i <= Ps_MAX; i += milestone) {
        pthread_mutex_lock(&mymutex);
        while (Ps < i) {
            pthread_cond_wait(&count_cv, &mymutex);
        }
        double I = (double)Zs / Ps * M_PI;
        
        printf("Trenutno št. poskusov: %ld približek: %f napaka: %f\n", Ps, I, 2-I);
        pthread_mutex_unlock(&mymutex);
    }


    for (int i = 0; i < N; i++) {
        pthread_join(niti[i], NULL);
    }

    clock_gettime(CLOCK_REALTIME, &end);
    double timer = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec)*1e-9;

    double I = (double)Zs / Ps * M_PI;

    printf("Integral: %lf, končni čas: %.3f sec\n", I, timer);
}