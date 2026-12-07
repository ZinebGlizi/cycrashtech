#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "csv.h"

/* Maillon de la liste chainee des victimes d'un vehicule */
typedef struct Victime
{
    short age;                  /* -1 si l'annee de naissance est inconnue */
    unsigned char type_usager;
    unsigned char genre;
    unsigned char gravite;
    struct Victime *suivant;

} Victime;

/* Maillon de la liste chainee des vehicules d'un accident */
typedef struct Vehicule
{
    int identifiant;
    signed char type_trajet;
    Victime *victimes;
    struct Vehicule *suivant;

} Vehicule;

/* Noeud de l'AVL : un accident, identifie par annee + collision_id */
typedef struct Accident
{
    long long cle;              /* ex : 200500000001 */
    int hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;

} Accident;

long long creer_cle(int annee, int identifiant_accident);

Accident *avl_inserer(Accident *racine, DonneesCSV donnees, int *erreur);

Accident *avl_chercher(Accident *racine, long long cle);

void afficher_accident(Accident *accident);

void liberer_avl(Accident *racine);

/* Lit tout le fichier CSV puis permet de rechercher un accident */
void crash_data_run(FILE *fichier);

#endif