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
    int bytesEcrits, bytesRecus;
    int rc;                  /* Size of received message */
    struct Requete UneRequeteR, UneRequeteE;
    struct VehiculeHV UnRecord;

    memset(&UneRequeteR, 0, sizeof(struct Requete));

    /* Receive message from client */
    if ((bytesRecus = read(clntSocket, &UneRequeteR, sizeof (struct Requete))) < 0)
        DieWithError("recv() failed");

    AfficheRequete(UneRequeteR ) ;

    while(bytesRecus!=0) 
    {   
        switch (UneRequeteR.Type)
        {
            case Question:
                rc = RechercheHV("VehiculesHV",UneRequeteR.Reference ,&UnRecord) ;
                printf("Bytes received : %d\n", bytesRecus); // Affiche bytes lus 

                memset(&UneRequeteE, 0, sizeof(struct Requete));

                if (rc == 1)
                {
                    fprintf(stderr, "res:%d --> Constructeur: %s | Modele: %s", rc, UnRecord.Constructeur, UnRecord.Modele);

                    UneRequeteE.Reference = UneRequeteR.Reference;
                    strncpy(UneRequeteE.Constructeur, UnRecord.Constructeur, sizeof(UneRequeteE.Constructeur));
                    strncpy(UneRequeteE.Modele, UnRecord.Modele, sizeof(UneRequeteE.Modele));
                    UneRequeteE.Quantite = UnRecord.Quantite;
                    UneRequeteE.Type = OK;
                    UneRequeteE.Puissance = UnRecord.Puissance;
                }
                else UneRequeteE.Type = Fail;

                bytesEcrits = send(clntSocket, &UneRequeteE, sizeof(struct Requete), 0);

                if (bytesEcrits == -1) DieWithError("Erreur lors du send");
                else
                {
                    printf("Bytes send %d\n", bytesEcrits);
                }

                break;

            default:
                fprintf(stderr, "Code incorrect %d\n", UneRequeteR.Type);
        }
        

    
        if ((bytesRecus = recv(clntSocket, &UneRequeteR, sizeof(struct Requete), 0)) < 0) DieWithError("recv() failed");
        else if (bytesRecus == 0) printf("Fermeture de connexion\n");

        }
        
        

    close(clntSocket);
}
