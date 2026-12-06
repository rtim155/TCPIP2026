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
    int recvMsgSize;  
    int rc;                  /* Size of received message */
    struct Requete UneRequeteR, UneRequeteE;
    struct VehiculeHV UnRecord;

    memset(&UneRequeteR, 0, sizeof(struct Requete));
    memset(&UneRequeteE, 0, sizeof(struct Requete));

    /* Receive message from client */
    if ((recvMsgSize = read(clntSocket, &UneRequeteR, sizeof (struct Requete))) < 0)
        DieWithError("recv() failed");

    while(recvMsgSize>0) 
    {   
        printf("Bytes received : %d\n", recvMsgSize); // Affiche bytes lus 

        AfficheRequete(UneRequeteR) ;
        /* Echo message back to client */

        rc = RechercheHV("VehiculesHV",UneRequeteR.Reference ,&UnRecord) ;

        if (rc)
        {
            strncpy(UneRequeteE.Constructeur, UnRecord.Constructeur, sizeof(UneRequeteE.Constructeur));
            strncpy(UneRequeteE.Modele, UnRecord.Modele, sizeof(UneRequeteE.Modele));
            UneRequeteE.Quantite = UnRecord.Quantite;
            UneRequeteE.Type = OK;
            UneRequeteE.Reference = UnRecord.Reference;
            UneRequeteE.Puissance = UnRecord.Puissance;

            printf("res :%d Reference:%s %s\n", rc, UnRecord.Constructeur, UnRecord.Modele);
        }
        else UneRequeteE.Type = Fail;

        bytesEcrits = write(clntSocket, &UneRequeteE, sizeof(struct Requete));

        if (bytesEcrits != sizeof(struct Requete))
        {
            DieWithError("send() failed");

        }

        printf("Bytes sent : %d\n", bytesEcrits); // Afficher Bytes ecrits

        /* See if there is more data to receive */
        if ((recvMsgSize = read(clntSocket, &UneRequeteR, sizeof (struct Requete))) < 0)
                DieWithError("recv() failed");
        }
        printf("Connexion Closed\n")  ;
        close(clntSocket);    /* Close client socket */
}
