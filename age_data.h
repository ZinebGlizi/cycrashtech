#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "csv.h"

/* Un maillon représente un âge */
typedef struct AgeStat
{
    int age;

    int nb_conducteurs;
    int nb_passagers;
    int nb_pietons;

    int nb_hommes;
    int nb_femmes;

    struct AgeStat *suivant;

} AgeStat;

int ajouter_donnee_age(AgeStat **liste, DonneesCSV donnees);

void afficher_statistiques_age(AgeStat *liste, int choix, int filtre);

void liberer_liste_ages(AgeStat *liste);

#endif


