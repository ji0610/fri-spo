#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include <string.h>
#include <unistd.h>

#define err(mess) { fprintf(stderr,"Error: %s.\n", mess); exit(1); }

/*
• Ustvari novo sporočilno vrsto. Pridobi identifikatorja semaforja in
deljenega pomnilnika.

• Na eno sekundo dostopa do deljenega pomnilnika in prebere vsebino.
Dostop je usklajen z generatorjem s pomočjo semaforja.

• Vsebino nato pošlje v sporočilno vrsto, vendar samo, če je bilo
drugačno od prejšnjega. S tem želimo zagotoviti, da bodo v sporočilni
vrsti samo unikatna sporočila.

• Zanka branja in pošiljanja sporočil se zaključi, ko prebere prazno
sporočilo (5. sporočilo generatorja). Prazno sporočilo prav tako
pošlje naprej v sporočilno vrsto. Nato izbriše semaforno polje in
deljeni pomnilnik ter se konča.
*/

struct mymsg {
    long mtype;
    char mtext[512];
};

void main() {
    
    int msgid;
    int shmid, semid;
    char *mem;
    char msg[512];
    char prev_msg[512] = "";


    if ((msgid = msgget(345, 0644 | IPC_CREAT)) < 0) {
        err("msgget")
    }

    // share mem, exists
    if ((shmid = shmget(123, 1024, 0644)) < 0) {
        err("shmid")
    }

    if ((mem = shmat(shmid, NULL, 0)) == (void *) -1) {
        err("shmat")
    }

    // sem, exists
    if ((semid = semget(234, 1, 0644)) < 0) {
        err("semid")
    }


    struct sembuf zakleni = {0, -1, 0};
    struct sembuf odkleni = {0, 1, 0};

    struct mymsg m;
    m.mtype = 1;

    for (;;) {
        semop(semid, &zakleni, 1);
        strcpy(msg, mem);
        semop(semid, &odkleni, 1);

        
        if (strcmp(msg, prev_msg) != 0) {
            strcpy(m.mtext, msg);
            msgsnd(msgid, &m, sizeof m.mtext, 0);
            strcpy(prev_msg, msg);
        }

        if (msg[0] == '\0') {
            break;
        }

        sleep(1);
    }

    shmdt(mem);
    semctl(semid, 0, IPC_RMID);
    shmctl(shmid, IPC_RMID, NULL);


}