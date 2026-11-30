
#ifndef CSV_H
#define CSV_H

#include <stdio.h>

typedef struct
{
    int annee;
    int identifiant_accident;
    int identifiant_vehicule;
    int emplacement;
    int type_usager;
    int gravite;
    int genre;
    int annee_naissance;
    int type_trajet;

} DonneesCSV;

int lire_ligne_csv(FILE *fichier, DonneesCSV *donnees);

#endif
