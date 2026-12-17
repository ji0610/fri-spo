#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <strings.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAXLINE 4096
#define SA struct sockaddr
#define err_sys(mess) { printf("Error: %s\n", mess); exit(1); }


void str_cli(FILE *fp, int sockfd) {

    char sendline[MAXLINE], recvline[MAXLINE];
    int n;

    while (fgets(sendline, MAXLINE, fp) != NULL) {

        if (write(sockfd, sendline, strlen(sendline)) < 0)
            err_sys("write");

        if ((n = read(sockfd, recvline, MAXLINE - 1)) < 0) {
            err_sys("read");
        } else if (n == 0) {
            err_sys("server terminated prematurely");
        }

        recvline[n] = '\0';

        if (fputs(recvline, stdout) == EOF)
            err_sys("fputs");
    }
}

int main(int argc, char *argv[]) {

    int sockfd, port;
    struct sockaddr_in servaddr;

    if (argc > 2)
        err_sys("Uporaba: ./client [vrata]")

    port = 9876;

    if (argc == 2)
        port = atoi(argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        err_sys("socket")
    
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);

    if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0)
        err_sys("inet_pton");

    if (connect(sockfd, (SA *)&servaddr, sizeof(servaddr)) < 0)
        err_sys("connect");

    str_cli(stdin, sockfd);

    close(sockfd);

    exit(0);
}
