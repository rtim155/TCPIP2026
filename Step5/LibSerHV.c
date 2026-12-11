#include "LibSerHV.h"

void DieWithError(char *errorMessage)
{
    perror(errorMessage);
    exit(1);
}

void AProposServeurHV(char *Version,char *Nom1,char* Nom2)
{
 printf("Version : %s \n",Version ) ;
 printf("Nom1 : %s \n",Nom1 ) ;
 printf("Nom2 : %s \n",Nom2 ) ;
}

int RechercheHV(char* NomFichier,int Reference ,struct VehiculeHV *UnRecord)
{
    FILE* fp;
    struct VehiculeHV tempo;
    
    printf("RechercheHV>\n");

    fp = fopen(NomFichier, "r");

    if (fp == NULL)
    {
        fprintf(stderr, "Echec Ouverture VehiculesHV\n");
        exit(1);
    }
    else fprintf(stderr, "Ouverture Reussie VehiculesHV\n");

    while (fread(&tempo, sizeof(tempo), 1, fp) == 1)
    {
        if (tempo.Reference == Reference)
        {
            *UnRecord = tempo;
            fclose(fp);
            printf("RechercheHV<\n");
            return 1;
        }
    }

    fclose(fp);
    printf("RechercheHV<\n");
    return(0);
}
