
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"

/* Initialise les statistiques des 20 années */
void initialiser_statistiques(StatistiquesAnnee statistiques[])
{
    int i;

    for (i = 0; i < NB_ANNEES; i++)
    {
        statistiques[i].annee = 2005 + i;
        statistiques[i].nb_accidents = 0;
        statistiques[i].nb_indemnes = 0;
        statistiques[i].nb_morts = 0;
        statistiques[i].nb_blesses_graves = 0;
        statistiques[i].nb_blesses_legers = 0;

        statistiques[i].accidents_vus = NULL;
        statistiques[i].capacite = 0;
    }
}


/* Ajoute les informations d'une victime aux statistiques */
int ajouter_donnee(StatistiquesAnnee statistiques[], DonneesCSV donnees)
{
    int indice;
    int id;
    unsigned char *nouveau_tableau;

    indice = donnees.annee - 2005;
    id = donnees.identifiant_accident;

    if (indice < 0 || indice >= NB_ANNEES || id < 0)
    {
        return 0;
    }

    /* Agrandit le tableau si nécessaire */
    if (id >= statistiques[indice].capacite)
    {
        int nouvelle_capacite = statistiques[indice].capacite;

        if (nouvelle_capacite == 0)
        {
            nouvelle_capacite = 10;
        }

        while (nouvelle_capacite <= id)
        {
            nouvelle_capacite = nouvelle_capacite * 2;
        }

        nouveau_tableau = realloc(statistiques[indice].accidents_vus,
                                  nouvelle_capacite * sizeof(unsigned char));

        if (nouveau_tableau == NULL)
        {
            return 0;
        }

        memset(nouveau_tableau + statistiques[indice].capacite,
               0,
               nouvelle_capacite - statistiques[indice].capacite);

        statistiques[indice].accidents_vus = nouveau_tableau;
        statistiques[indice].capacite = nouvelle_capacite;
    }

    /* Compte l'accident seulement s'il n'a pas déjà été vu */
    if (statistiques[indice].accidents_vus[id] == 0)
    {
        statistiques[indice].accidents_vus[id] = 1;
        statistiques[indice].nb_accidents++;
    }

    /* Compte la gravité de la victime */
    switch (donnees.gravite)
    {
        case 1:
            statistiques[indice].nb_indemnes++;
            break;

        case 2:
            statistiques[indice].nb_morts++;
            break;

        case 3:
            statistiques[indice].nb_blesses_graves++;
            break;

        case 4:
            statistiques[indice].nb_blesses_legers++;
            break;
    }

    return 1;
}


/* Affiche les statistiques d'une année */
void afficher_statistiques(StatistiquesAnnee statistiques[], int annee)
{
    int indice;

    indice = annee - 2005;

    if (indice < 0 || indice >= NB_ANNEES)
    {
        printf("Annee invalide.\n");
        return;
    }

    printf("\nStatistiques pour l'annee %d\n", annee);
    printf("Nombre d'accidents : %d\n", statistiques[indice].nb_accidents);
    printf("Nombre d'indemnes : %d\n", statistiques[indice].nb_indemnes);
    printf("Nombre de morts : %d\n", statistiques[indice].nb_morts);
    printf("Nombre de blesses graves : %d\n", statistiques[indice].nb_blesses_graves);
    printf("Nombre de blesses legers : %d\n", statistiques[indice].nb_blesses_legers);
}


/* Libère la mémoire utilisée */
void liberer_statistiques(StatistiquesAnnee statistiques[])
{
    int i;

    for (i = 0; i < NB_ANNEES; i++)
    {
        free(statistiques[i].accidents_vus);
    }
}
