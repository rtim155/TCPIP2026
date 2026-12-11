#ifndef DATAH

#define DATAH
#include <time.h>

struct VehiculeHV
{ 
    int  Supprime;
    int  Reference;
	char Constructeur[30];
   	char Modele[30];
	int  Quantite;
	int Puissance;    
};

struct FactureHV
{
	int NumeroFacturation;
    char Acheteur[40];
	time_t DateFacturation;
	int Quantite;
	int Reference;
};

#endif
