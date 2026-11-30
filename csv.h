
#include <stdio.h>
#include "csv.h"

/*
 * Lit une ligne du fichier CSV
 * et range les informations dans la structure DonneesCSV.
 */
int lire_ligne_csv(FILE *fichier, DonneesCSV *donnees)
{
    char ligne[256];

    /* On lit une ligne du fichier */
    if (fgets(ligne, sizeof(ligne), fichier) == NULL)
    {
        if (ferror(fichier))
        {
            return -1;
        }

        return 0;
    }

    /* On récupère les 9 valeurs de la ligne */
    if (sscanf(ligne, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
               &donnees->annee,
               &donnees->identifiant_accident,
               &donnees->identifiant_vehicule,
               &donnees->emplacement,
               &donnees->type_usager,
               &donnees->gravite,
               &donnees->genre,
               &donnees->annee_naissance,
               &donnees->type_trajet) != 9)
    {
        return -1;
    }

    return 1;
}
