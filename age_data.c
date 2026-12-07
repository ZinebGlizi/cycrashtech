#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

/* Ajoute une victime dans la liste des âges */
int ajouter_donnee_age(AgeStat **liste, DonneesCSV donnees)
{
    int age;
    AgeStat *courant;
    AgeStat *precedent;
    AgeStat *nouveau;

    /* On vérifie que l'année de naissance est connue */
    if (donnees.annee_naissance <= 0 ||
        donnees.annee_naissance > donnees.annee)
    {
        return 1;
    }

    age = donnees.annee - donnees.annee_naissance;

    /* La liste est triee par age croissant : on cherche l'age ou sa place */
    precedent = NULL;
    courant = *liste;

    while (courant != NULL && courant->age < age)
    {
        precedent = courant;
        courant = courant->suivant;
    }

    /* Si l'age n'existe pas, on cree un nouveau maillon */
    if (courant == NULL || courant->age != age)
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

        nouveau->suivant = courant;

        if (precedent == NULL)
        {
            *liste = nouveau;
        }
        else
        {
            precedent->suivant = nouveau;
        }

        courant = nouveau;
    }

    /* On compte le type d'usager */
    if (donnees.type_usager == 1)
    {
        courant->nb_conducteurs++;
    }
    else if (donnees.type_usager == 2)
    {
        courant->nb_passagers++;
    }
    else if (donnees.type_usager == 3)
    {
        courant->nb_pietons++;
    }

    /* On compte le genre */
    if (donnees.genre == 1)
    {
        courant->nb_hommes++;
    }
    else if (donnees.genre == 2)
    {
        courant->nb_femmes++;
    }

    return 1;
}


#define LARGEUR_BARRE 40

/* Donne le nombre de personnes d'un age selon le choix et le filtre */
int compter_age(AgeStat *maillon, int choix, int filtre)
{
    int nombre = 0;

    if (choix == 1)
    {
        if (filtre == 0)
        {
            nombre = maillon->nb_conducteurs + maillon->nb_passagers + maillon->nb_pietons;
        }
        else if (filtre == 1)
        {
            nombre = maillon->nb_conducteurs;
        }
        else if (filtre == 2)
        {
            nombre = maillon->nb_passagers;
        }
        else if (filtre == 3)
        {
            nombre = maillon->nb_pietons;
        }
    }
    else if (choix == 2)
    {
        if (filtre == 0)
        {
            nombre = maillon->nb_hommes + maillon->nb_femmes;
        }
        else if (filtre == 1)
        {
            nombre = maillon->nb_hommes;
        }
        else if (filtre == 2)
        {
            nombre = maillon->nb_femmes;
        }
    }

    return nombre;
}


/* Affiche une barre de 'longueur' caracteres # */
void afficher_barre(int longueur)
{
    int i;

    for (i = 0; i < longueur; i++)
    {
        printf("#");
    }
}


/* Affiche 'longueur' espaces (pour aligner les barres) */
void afficher_espaces(int longueur)
{
    int i;

    for (i = 0; i < longueur; i++)
    {
        printf(" ");
    }
}


/* Pyramide des ages : hommes a gauche, femmes a droite */
void afficher_pyramide_genre(AgeStat *liste, int total)
{
    AgeStat *courant;
    int maximum = 0;
    int longueur_h;
    int longueur_f;

    /* On cherche le plus grand nombre pour calculer la taille des barres */
    courant = liste;
    while (courant != NULL)
    {
        if (courant->nb_hommes > maximum)
        {
            maximum = courant->nb_hommes;
        }
        if (courant->nb_femmes > maximum)
        {
            maximum = courant->nb_femmes;
        }
        courant = courant->suivant;
    }

    printf("\nPyramide des ages : HOMMES (gauche) | AGE | FEMMES (droite)\n\n");

    courant = liste;
    while (courant != NULL)
    {
        if (courant->nb_hommes + courant->nb_femmes > 0)
        {
            longueur_h = courant->nb_hommes * LARGEUR_BARRE / maximum;
            longueur_f = courant->nb_femmes * LARGEUR_BARRE / maximum;

            /* Cote des hommes : pourcentage, espaces puis barre */
            printf("%7.4f %% ", courant->nb_hommes * 100.0 / total);
            afficher_espaces(LARGEUR_BARRE - longueur_h);
            afficher_barre(longueur_h);

            /* Age au milieu */
            printf(" | %3d | ", courant->age);

            /* Cote des femmes : barre, espaces puis pourcentage */
            afficher_barre(longueur_f);
            afficher_espaces(LARGEUR_BARRE - longueur_f);
            printf(" %7.4f %%\n", courant->nb_femmes * 100.0 / total);
        }

        courant = courant->suivant;
    }
}


/* Affiche les statistiques par age */
void afficher_statistiques_age(AgeStat *liste, int choix, int filtre)
{
    AgeStat *courant;
    int total = 0;
    int maximum = 0;
    int nombre;
    int longueur;

    /* On calcule le total et le plus grand nombre */
    courant = liste;
    while (courant != NULL)
    {
        nombre = compter_age(courant, choix, filtre);
        total = total + nombre;

        if (nombre > maximum)
        {
            maximum = nombre;
        }

        courant = courant->suivant;
    }

    if (total == 0)
    {
        printf("Aucune donnee a afficher.\n");
        return;
    }

    /* Hommes + femmes : pyramide a deux cotes */
    if (choix == 2 && filtre == 0)
    {
        afficher_pyramide_genre(liste, total);
        return;
    }

    /* Sinon : une seule barre par age */
    printf("\nPyramide des ages\n");
    printf("Age | Nombre | Pourcentage | Barre\n");

    courant = liste;
    while (courant != NULL)
    {
        nombre = compter_age(courant, choix, filtre);

        if (nombre > 0)
        {
            longueur = nombre * LARGEUR_BARRE / maximum;

            if (longueur == 0)
            {
                longueur = 1; /* au moins un # pour les petits nombres */
            }

            printf("%3d | %d | %.4f %% | ", courant->age, nombre, nombre * 100.0 / total);
            afficher_barre(longueur);
            printf("\n");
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


/* Lit un entier au clavier ; renvoie -1 en cas d'erreur */
static int lire_entier(void)
{
    char tampon[64];
    int valeur;

    if (fgets(tampon, sizeof(tampon), stdin) == NULL ||
        sscanf(tampon, "%d", &valeur) != 1)
    {
        return -1;
    }

    return valeur;
}


/* Lit le fichier CSV puis affiche les statistiques par age */
void age_data_run(FILE *fichier)
{
    AgeStat *liste = NULL;
    DonneesCSV donnees;
    int resultat;
    int choix;
    int filtre;

    while ((resultat = lire_ligne_csv(fichier, &donnees)) != 0)
    {
        if (resultat < 0)
        {
            continue; /* ligne mal formee : on l'ignore */
        }

        if (ajouter_donnee_age(&liste, donnees) == 0)
        {
            printf("Erreur : memoire insuffisante.\n");
            liberer_liste_ages(liste);
            return;
        }
    }

    printf("Statistiques par :\n");
    printf("  1 - type d'usager\n");
    printf("  2 - genre\n");
    printf("Votre choix : ");
    choix = lire_entier();

    if (choix == 1)
    {
        printf("Filtre : 0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons : ");
        filtre = lire_entier();

        if (filtre < 0 || filtre > 3)
        {
            printf("Filtre invalide.\n");
            liberer_liste_ages(liste);
            return;
        }
    }
    else if (choix == 2)
    {
        printf("Filtre : 0 = tous, 1 = hommes, 2 = femmes : ");
        filtre = lire_entier();

        if (filtre < 0 || filtre > 2)
        {
            printf("Filtre invalide.\n");
            liberer_liste_ages(liste);
            return;
        }
    }
    else
    {
        printf("Choix invalide.\n");
        liberer_liste_ages(liste);
        return;
    }

    afficher_statistiques_age(liste, choix, filtre);
    liberer_liste_ages(liste);
}
