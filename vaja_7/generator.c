#include <stdio.h>
#include <sys/shm.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define err(mess) { fprintf(stderr,"Error: %s.\n", mess); exit(1); }

/*
• Ustvari kos deljenega pomnilnika in semafor. Tega tudi nastavi na
začetno vrednost.

• Na vsaki 2 sekundi zapiše sporočilo v deljeni pomnilnik. Sporočilo naj
ima lastno številko in nekaj poljubnega besedila. Primer dveh
sporočil:
    ID 1: To je sporocilo.
    ID 2: To je sporocilo.

• Pošlje naj 5 sporočil. Zadnje (5.) naj bo prazno ('\0').

• Pred pisanjem v deljeni pomnilnik mora program zakleniti semafor in
po pisanju ga mora odkleniti. Pred odklepom naj čaka še 2 sekundi.
Torej: program 2 sekundi preživi izven semaforjev in 2 sekundi
znotraj semaforjev (varovanega območja).
*/

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;  
};



void main() {

    int shmid, semid;
    char *mem;

    // share mem
    if ((shmid = shmget(123, 1024, 0644 | IPC_CREAT)) < 0) {
        err("shmid")
    }

    if ((mem = shmat(shmid, NULL, 0)) == (void *) -1) {
        err("shmat")
    }

    // sem
    if ((semid = semget(234, 1, 0644 | IPC_CREAT)) < 0) {
        err("semid")
    }

    union semun arg;
    arg.val = 1;

    if (semctl(semid, 0, SETVAL, arg) == -1) {
        err("semctl")
    }

    struct sembuf zakleni = {0, -1, 0};
    struct sembuf odkleni = {0, 1, 0};

    for (int i = 0; i < 5; i++) {
        semop(semid, &zakleni, 1);

        if (i == 4) {
            sprintf(mem, "");
        } else {
            sprintf(mem, "ID %d: To je sporocilo.", i+1);
        }
        
        sleep(2);
        semop(semid, &odkleni, 1);
        sleep(2);
    }

}