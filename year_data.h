#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "csv.h"

#define NB_ANNEES 20

typedef struct
{
    int annee;
    int nb_accidents;
    int nb_indemnes;
    int nb_morts;
    int nb_blesses_graves;
    int nb_blesses_legers;

    unsigned char *accidents_vus;
    int capacite;

} StatistiquesAnnee;

void initialiser_statistiques(StatistiquesAnnee statistiques[]);

int ajouter_donnee(StatistiquesAnnee statistiques[], DonneesCSV donnees);

void afficher_statistiques(StatistiquesAnnee statistiques[], int annee);

void liberer_statistiques(StatistiquesAnnee statistiques[]);

void year_data_run(FILE *fichier);


#endif

