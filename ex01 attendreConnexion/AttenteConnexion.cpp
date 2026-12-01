#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h> // pour memset
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main()
{
int sEcoute;
printf("pid = %d\n",getpid());
// Creation de la socket
if ((sEcoute = socket(AF_INET, SOCK_STREAM, 0)) == -1)
{
perror("Erreur de socket()");
exit(1);
}
printf("socket creee = %d\n",sEcoute);

// Préparation de l'adresse + Port
struct sockaddr_in echoServAddr ;

memset(&echoServAddr, 0, sizeof(echoServAddr));   /* Zero out structure */
echoServAddr.sin_family = AF_INET;                /* Internet address family */
echoServAddr.sin_addr.s_addr = htonl(INADDR_ANY); /* Any interface */
echoServAddr.sin_port = htons(5000);      /* Local port */

 /* Bind to the local address */
if (bind(sEcoute, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) < 0)
{
perror("Erreur de bind()");
exit(1);
}
printf("bind() reussi !\n");
// Mise à l'écoute de la socket
if (listen(sEcoute,SOMAXCONN) == -1)
{
perror("Erreur de listen()");
exit(1);
}
printf("listen() reussi !\n");
// Attente d'une connexion
int sService;
if ((sService = accept(sEcoute,NULL,NULL)) == -1)
{
perror("Erreur de accept()");
exit(1);

}
printf("accept() reussi !");
printf("socket de service = %d\n",sService);
// Recuperation d'information sur le client connecte
char host[NI_MAXHOST];
char port[NI_MAXSERV];
struct sockaddr_in adrClient; socklen_t adrClientLen = sizeof(struct sockaddr_in); // nécessaire
getpeername(sService,(struct sockaddr*)&adrClient,&adrClientLen);
getnameinfo((struct sockaddr*)&adrClient,adrClientLen,
host,NI_MAXHOST,
port,NI_MAXSERV,
NI_NUMERICSERV | NI_NUMERICHOST);
printf("Client connecte --> Adresse IP: %s -- Port: %s\n",host,port);
pause();
}
