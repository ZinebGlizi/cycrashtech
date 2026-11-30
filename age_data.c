
#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

/* Ajoute une victime dans la liste des âges */
int ajouter_donnee_age(AgeStat **liste, DonneesCSV donnees)
{
    int age;
    AgeStat *courant;
    AgeStat *nouveau;

    /* On vérifie que l'année de naissance est connue */
    if (donnees.annee_naissance <= 0 ||
        donnees.annee_naissance > donnees.annee)
    {
        return 1;
    }

    age = donnees.annee - donnees.annee_naissance;

    courant = *liste;

    /* On cherche si cet âge existe déjà */
    while (courant != NULL && courant->age != age)
    {
        courant = courant->suivant;
    }

    /* Si l'âge n'existe pas, on crée un nouveau maillon */
    if (courant == NULL)
    {
        nouveau = malloc(sizeof(AgeStat));

        if (nouveau == NULL)
        {
            return 0;
        }

        nouveau->age = age;
        nouveau->nb_conducteurs = 0;
        nouveau->nb_passagers = 0;
        nouveau->nb_pietons = 0;
        nouveau->nb_hommes = 0;
        nouveau->nb_femmes = 0;

        nouveau->suivant = *liste;
        *liste = nouveau;

        courant = nouveau;
    }

    /* On compte le type d'usager */
    switch (donnees.type_usager)
    {
        case 1:
            courant->nb_conducteurs++;
            break;

        case 2:
            courant->nb_passagers++;
            break;

        case 3:
            courant->nb_pietons++;
            break;
    }

    /* On compte le genre */
    switch (donnees.genre)
    {
        case 1:
            courant->nb_hommes++;
            break;

        case 2:
            courant->nb_femmes++;
            break;
    }

    return 1;
}


/* Affiche les statistiques par âge */
void afficher_statistiques_age(AgeStat *liste, int choix, int filtre)
{
    AgeStat *courant;
    int total = 0;
    int nombre;

    /* On calcule le total des personnes concernées par le filtre */
    courant = liste;

    while (courant != NULL)
    {
        if (choix == 1)
        {
            if (filtre == 0)
            {
                total += courant->nb_conducteurs
                       + courant->nb_passagers
                       + courant->nb_pietons;
            }
            else if (filtre == 1)
            {
                total += courant->nb_conducteurs;
            }
            else if (filtre == 2)
            {
                total += courant->nb_passagers;
            }
            else if (filtre == 3)
            {
                total += courant->nb_pietons;
            }
        }
        else if (choix == 2)
        {
            if (filtre == 0)
            {
                total += courant->nb_hommes + courant->nb_femmes;
            }
            else if (filtre == 1)
            {
                total += courant->nb_hommes;
            }
            else if (filtre == 2)
            {
                total += courant->nb_femmes;
            }
        }

        courant = courant->suivant;
    }

    if (total == 0)
    {
        printf("Aucune donnee a afficher.\n");
        return;
    }

    /* On affiche les statistiques */
    printf("\nStatistiques par age\n");
    printf("Age | Nombre | Pourcentage\n");

    courant = liste;

    while (courant != NULL)
    {
        nombre = 0;

        if (choix == 1)
        {
            if (filtre == 0)
            {
                nombre = courant->nb_conducteurs
                       + courant->nb_passagers
                       + courant->nb_pietons;
            }
            else if (filtre == 1)
            {
                nombre = courant->nb_conducteurs;
            }
            else if (filtre == 2)
            {
                nombre = courant->nb_passagers;
            }
            else if (filtre == 3)
            {
                nombre = courant->nb_pietons;
            }
        }
        else if (choix == 2)
        {
            if (filtre == 0)
            {
                nombre = courant->nb_hommes + courant->nb_femmes;
            }
            else if (filtre == 1)
            {
                nombre = courant->nb_hommes;
            }
            else if (filtre == 2)
            {
                nombre = courant->nb_femmes;
            }
        }

        if (nombre > 0)
        {
            printf("%d | %d | %.2f %%\n",
                   courant->age,
                   nombre,
                   nombre * 100.0 / total);
        }

        courant = courant->suivant;
    }
}


/* Libère tous les maillons de la liste */
void liberer_liste_ages(AgeStat *liste)
{
    AgeStat *courant;
    AgeStat *suivant;

    courant = liste;

    while (courant != NULL)
    {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}
