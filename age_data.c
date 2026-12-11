#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

#define LARGEUR_BARRE 40


/* Ajoute une victime dans la liste des ages */
int ajouter_donnee_age(AgeStat **liste, DonneesCSV donnees)
{
    int age;
    int genre;
    int type;
    int i;
    int j;
    AgeStat *courant;
    AgeStat *precedent;
    AgeStat *nouveau;

    /* On verifie que l'annee de naissance est connue */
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

        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 4; j++)
            {
                nouveau->nombre[i][j] = 0;
            }
        }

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

    /* On range la victime dans la bonne case : [genre][type d'usager] */
    genre = donnees.genre;
    if (genre < 0 || genre > 2)
    {
        genre = 0; /* genre inconnu */
    }

    type = donnees.type_usager;
    if (type < 0 || type > 3)
    {
        type = 0; /* type inconnu */
    }

    courant->nombre[genre][type]++;

    return 1;
}


/* Donne le nombre de personnes d'un age pour un genre et un type d'usager.
   genre : 0 = tous, 1 = hommes, 2 = femmes
   type : 0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons */
int compter_age(AgeStat *maillon, int genre, int type)
{
    int total = 0;
    int g;
    int t;

    for (g = 0; g < 3; g++)
    {
        for (t = 0; t < 4; t++)
        {
            if ((genre == 0 || genre == g) && (type == 0 || type == t))
            {
                total = total + maillon->nombre[g][t];
            }
        }
    }

    return total;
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


/* Rappelle les choix de l'utilisateur */
void afficher_choix(int type, int genre)
{
    printf("\nUsagers : ");

    if (type == 0)
    {
        printf("tous");
    }
    else if (type == 1)
    {
        printf("conducteurs");
    }
    else if (type == 2)
    {
        printf("passagers");
    }
    else
    {
        printf("pietons");
    }

    printf(" | Genre : ");

    if (genre == 0)
    {
        printf("hommes et femmes");
    }
    else if (genre == 1)
    {
        printf("hommes");
    }
    else
    {
        printf("femmes");
    }

    printf("\n\n");
}


/* Pyramide des ages : hommes a gauche, femmes a droite */
void afficher_pyramide_genre(AgeStat *liste, int type)
{
    AgeStat *courant;
    int nb_hommes;
    int nb_femmes;
    int total = 0;
    int maximum = 0;
    int longueur_h;
    int longueur_f;

    /* On calcule le total et le plus grand nombre (pour la taille des barres) */
    courant = liste;
    while (courant != NULL)
    {
        nb_hommes = compter_age(courant, 1, type);
        nb_femmes = compter_age(courant, 2, type);

        total = total + nb_hommes + nb_femmes;

        if (nb_hommes > maximum)
        {
            maximum = nb_hommes;
        }
        if (nb_femmes > maximum)
        {
            maximum = nb_femmes;
        }

        courant = courant->suivant;
    }

    if (total == 0)
    {
        printf("Aucune donnee a afficher.\n");
        return;
    }

    printf("Pyramide des ages : HOMMES (gauche) | AGE | FEMMES (droite)\n\n");

    courant = liste;
    while (courant != NULL)
    {
        nb_hommes = compter_age(courant, 1, type);
        nb_femmes = compter_age(courant, 2, type);

        if (nb_hommes + nb_femmes > 0)
        {
            longueur_h = nb_hommes * LARGEUR_BARRE / maximum;
            longueur_f = nb_femmes * LARGEUR_BARRE / maximum;

            /* Cote des hommes : pourcentage, espaces puis barre */
            printf("%7.4f %% ", nb_hommes * 100.0 / total);
            afficher_espaces(LARGEUR_BARRE - longueur_h);
            afficher_barre(longueur_h);

            /* Age au milieu */
            printf(" | %3d | ", courant->age);

            /* Cote des femmes : barre, espaces puis pourcentage */
            afficher_barre(longueur_f);
            afficher_espaces(LARGEUR_BARRE - longueur_f);
            printf(" %7.4f %%\n", nb_femmes * 100.0 / total);
        }

        courant = courant->suivant;
    }
}


/* Une seule barre par age (un seul genre) */
void afficher_histogramme(AgeStat *liste, int type, int genre)
{
    AgeStat *courant;
    int nombre;
    int total = 0;
    int maximum = 0;
    int longueur;

    /* On calcule le total et le plus grand nombre */
    courant = liste;
    while (courant != NULL)
    {
        nombre = compter_age(courant, genre, type);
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

    printf("Age | Nombre | Pourcentage | Barre\n");

    courant = liste;
    while (courant != NULL)
    {
        nombre = compter_age(courant, genre, type);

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


/* Affiche les statistiques par age */
void afficher_statistiques_age(AgeStat *liste, int type, int genre)
{
    afficher_choix(type, genre);

    if (genre == 0)
    {
        afficher_pyramide_genre(liste, type);
    }
    else
    {
        afficher_histogramme(liste, type, genre);
    }
}


/* Libere tous les maillons de la liste */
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


/* Lit le fichier CSV puis affiche la pyramide des ages */
void age_data_run(FILE *fichier)
{
    AgeStat *liste = NULL;
    DonneesCSV donnees;
    int resultat;
    int type;
    int genre;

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

    printf("Pyramide des ages\n\n");

    printf("Quel type d'usager ?\n");
    printf("  0 - tous\n");
    printf("  1 - conducteurs\n");
    printf("  2 - passagers\n");
    printf("  3 - pietons\n");
    printf("Votre choix : ");
    type = lire_entier();

    if (type < 0 || type > 3)
    {
        printf("Choix invalide.\n");
        liberer_liste_ages(liste);
        return;
    }

    printf("\nQuel genre ?\n");
    printf("  0 - hommes et femmes (pyramide a deux cotes)\n");
    printf("  1 - hommes seulement\n");
    printf("  2 - femmes seulement\n");
    printf("Votre choix : ");
    genre = lire_entier();

    if (genre < 0 || genre > 2)
    {
        printf("Choix invalide.\n");
        liberer_liste_ages(liste);
        return;
    }

    afficher_statistiques_age(liste, type, genre);
    liberer_liste_ages(liste);
}
