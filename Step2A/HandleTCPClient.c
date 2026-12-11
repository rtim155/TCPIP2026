#include <stdio.h>      /* for printf() and fprintf() */
#include <sys/socket.h> /* for recv() and send() */
#include <unistd.h>     /* for close() */
#include <string.h>
#include "LibSerHV.h"
#include "Requete.h"
#include "data.h"

#define RCVBUFSIZE 32   /* Size of receive buffer */


void HandleTCPClient(int clntSocket)
{
    int bytesEcrits;
    int recvMsgSize;                    /* Size of received message */
    struct Requete UneRequete ;

    /* Receive message from client */
    if ((recvMsgSize = read(clntSocket, &UneRequete, sizeof (struct Requete))) < 0)
        DieWithError("recv() failed");
    
    while(recvMsgSize>0) 
    {   
        AfficheRequete(UneRequete) ;
        /* Echo message back to client */

        printf("Bytes received : %d\n", recvMsgSize); // Affiche bytes lus 

        bytesEcrits = write(clntSocket, &UneRequete, recvMsgSize);

        if (bytesEcrits != recvMsgSize)
        {
            DieWithError("send() failed");

        }

        printf("Bytes sent : %d\n", bytesEcrits); // Afficher Bytes ecrits

        /* See if there is more data to receive */
        if ((recvMsgSize = read(clntSocket, &UneRequete, sizeof (struct Requete))) < 0)
                DieWithError("recv() failed");
        }
        printf("Connexion Closed\n")  ;
        close(clntSocket);    /* Close client socket */
}
