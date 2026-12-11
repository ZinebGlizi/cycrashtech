#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "csv.h"

/* Un maillon represente un age.
   nombre[genre][type] compte les victimes de cet age :
     genre : 0 = inconnu, 1 = homme, 2 = femme
     type  : 0 = inconnu, 1 = conducteur, 2 = passager, 3 = pieton */
typedef struct AgeStat
{
    int age;
    int nombre[3][4];
    struct AgeStat *suivant;

} AgeStat;

int ajouter_donnee_age(AgeStat **liste, DonneesCSV donnees);

/* type : 0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons
   genre : 0 = hommes et femmes (pyramide a deux cotes), 1 = hommes, 2 = femmes */
void afficher_statistiques_age(AgeStat *liste, int type, int genre);

void liberer_liste_ages(AgeStat *liste);

/* Lit le fichier CSV puis affiche la pyramide des ages (avec un petit menu) */
void age_data_run(FILE *fichier);

#endif
