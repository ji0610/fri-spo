#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#define SA struct sockaddr
#define LISTENQ 1024
#define MAXLINE 1024
#define err_sys(mess) { printf("Error: %s\n", mess); exit(1); }

void str_calc(int sockfd) {

    char buf[MAXLINE], odgovor[MAXLINE];
    ssize_t n;
    double num1, num2, res;
    char op;


    while ((n = read(sockfd, buf, MAXLINE - 1)) > 0) {
        
        buf[n] = '\0';
        strcpy(odgovor, "NAPAKA\n");

        if (sscanf(buf, "%lf %c %lf", &num1, &op, &num2) == 3) {

            if (op == '+' || op == '-' || op == '*' || (op == '/' && num2 != 0)) {

                if (op == '+')
                    res = num1 + num2;
                else if (op == '-')
                    res = num1 - num2;
                else if (op == '*')
                    res = num1 * num2;
                else
                    res = num1 / num2;

                sprintf(odgovor, "%.2f %c %.2f = %.2f\n", num1, op, num2, res);
            }
        }

        if (write(sockfd, odgovor, strlen(odgovor)) < 0)
        {
            printf("Error: write error\n");
            break;
        }
    }

    if (n < 0)
        printf("Error: read\n");
}

int main(int argc, char *argv[]) {

    int listenfd, connfd, port, optval = 1;
    socklen_t clilen;
    struct sockaddr_in cliaddr, servaddr;
    char cliip[INET_ADDRSTRLEN];

    if (argc > 2)
        err_sys("Uporaba: ./server [vrata]")

    port = 9876;

    if (argc == 2)
        port = atoi(argv[1]);

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        err_sys("socket")


    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0)
        err_sys("setsockopt")

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);

    if (bind(listenfd, (SA *)&servaddr, sizeof(servaddr)) < 0)
        err_sys("bind");
    if (listen(listenfd, LISTENQ) < 0)
        err_sys("listen");

    for (;;) {

        clilen = sizeof(cliaddr);

        if ((connfd = accept(listenfd, (SA *)&cliaddr, &clilen)) < 0)
            err_sys("accept")

        inet_ntop(AF_INET, &cliaddr.sin_addr, cliip, sizeof(cliip));
        printf("Nova povezava: %s:%d\n", cliip, ntohs(cliaddr.sin_port));

        str_calc(connfd);

        if (close(connfd) < 0)
            err_sys("close")
    }
}
