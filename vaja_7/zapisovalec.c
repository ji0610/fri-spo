#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/msg.h>

#define err(mess) { fprintf(stderr,"Error: %s.\n", mess); exit(1); }

/*
• Odpre datoteko za pisanje – ime dobi kot vhodni argument.
• Pridobi indentifikator sporočilne vrste.
• Bere sporočila iz vrste in jih zapisuje v datoteko.
• Ko prejme prazno sporočilo, zapre datoteko, pobriše sporočilno
vrsto in se konča.
*/

struct mymsg {
    long mtype;
    char mtext[512];
};

void main(int argc, char *argv[]) {
    
    if (argc != 2) {
        printf("Uporaba: %s <ime_izhodne_datoteke>", argv[0]);
        exit(1);
    }

    FILE *f = fopen(argv[1], "w");
    if (f == NULL) {
        err("fopen")
    }

    int msgid, msg_len;
    struct mymsg m;

    if ((msgid = msgget(345, 0644 | IPC_CREAT)) < 0) {
        err("msgget")
    }

    for (;;) {
        if ((msg_len = msgrcv(msgid, &m, sizeof m.mtext, 0, 0)) == -1)
            err("msgrcv")

        if (m.mtext[0] == '\0') {
            break;
        }
        fprintf(f, "%s\n", m.mtext);
    }

    fclose(f);
    msgctl(msgid, IPC_RMID, 0);

}