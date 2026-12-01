#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc,char* argv[])
{
if (argc != 3)
{
printf("Erreur, usage :\n");
printf("DemandeConnexion ipServeur portServeur\n");
exit(1);
}
int sClient;
printf("pid = %d\n",getpid());
// Creation de la socket
if ((sClient = socket(AF_INET, SOCK_STREAM, 0)) == -1)
{

perror("Erreur de socket()");
exit(1);
}
printf("socket creee = %d\n",sClient);
// Construction de l'adresse du serveur
char *servIP ;
int echoServPort ;

 servIP = argv[1] ;       /* First argument server Ip address */ 
 echoServPort = atoi(argv[2]);  /* Second argument local port */
 
 struct sockaddr_in echoServAddr ;
 memset(&echoServAddr, 0, sizeof(echoServAddr));   /* Zero out structure */
 
 echoServAddr.sin_family = AF_INET;                /* Internet address family */
 echoServAddr.sin_addr.s_addr = inet_addr(servIP); /* Server Ip  String to Ipv4 */
 echoServAddr.sin_port = htons(echoServPort);      /* Local port */

// Demande de connexion
if (connect(sClient, (struct sockaddr *) &echoServAddr, sizeof(echoServAddr)) == -1)
{
perror("Erreur de connect()");
exit(1);
}
printf("connect() reussi !");
pause();
}
