#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

/* Cree la cle d'un accident : annee puis collision_id sur 8 chiffres */
long long creer_cle(int annee, int identifiant_accident)
{
    return (long long)annee * 100000000LL + identifiant_accident;
}


/* ---------- Outils pour l'AVL ---------- */

/* Hauteur d'un noeud (0 si le noeud n'existe pas) */
static int hauteur(Accident *noeud)
{
    if (noeud == NULL)
    {
        return 0;
    }

    return noeud->hauteur;
}


/* Recalcule la hauteur d'un noeud a partir de ses deux fils */
static void maj_hauteur(Accident *noeud)
{
    int hg = hauteur(noeud->gauche);
    int hd = hauteur(noeud->droite);

    if (hg > hd)
    {
        noeud->hauteur = hg + 1;
    }
    else
    {
        noeud->hauteur = hd + 1;
    }
}


/* Rotation a droite : le fils gauche devient la racine */
static Accident *rotation_droite(Accident *y)
{
    Accident *x = y->gauche;

    y->gauche = x->droite;
    x->droite = y;

    maj_hauteur(y);
    maj_hauteur(x);

    return x;
}


/* Rotation a gauche : le fils droit devient la racine */
static Accident *rotation_gauche(Accident *x)
{
    Accident *y = x->droite;

    x->droite = y->gauche;
    y->gauche = x;

    maj_hauteur(x);
    maj_hauteur(y);

    return y;
}


/* Reequilibre un noeud si necessaire et renvoie la nouvelle racine */
static Accident *equilibrer(Accident *noeud)
{
    int desequilibre;

    maj_hauteur(noeud);
    desequilibre = hauteur(noeud->gauche) - hauteur(noeud->droite);

    /* Trop lourd a gauche */
    if (desequilibre > 1)
    {
        if (hauteur(noeud->gauche->gauche) < hauteur(noeud->gauche->droite))
        {
            noeud->gauche = rotation_gauche(noeud->gauche);
        }
        return rotation_droite(noeud);
    }

    /* Trop lourd a droite */
    if (desequilibre < -1)
    {
        if (hauteur(noeud->droite->droite) < hauteur(noeud->droite->gauche))
        {
            noeud->droite = rotation_droite(noeud->droite);
        }
        return rotation_gauche(noeud);
    }

    return noeud;
}


/* ---------- Ajout des vehicules et des victimes ---------- */

/* Ajoute une victime a son vehicule (le vehicule est cree s'il n'existe pas) */
static int ajouter_victime(Accident *accident, DonneesCSV donnees)
{
    Vehicule *vehicule;
    Victime *victime;

    /* On cherche le vehicule dans la liste */
    vehicule = accident->vehicules;
    while (vehicule != NULL && vehicule->identifiant != donnees.identifiant_vehicule)
    {
        vehicule = vehicule->suivant;
    }

    /* Vehicule inconnu : on le cree en tete de liste */
    if (vehicule == NULL)
    {
        vehicule = malloc(sizeof(Vehicule));
        if (vehicule == NULL)
        {
            return 0;
        }

        vehicule->identifiant = donnees.identifiant_vehicule;
        vehicule->type_trajet = (signed char)donnees.type_trajet;
        vehicule->victimes = NULL;
        vehicule->suivant = accident->vehicules;
        accident->vehicules = vehicule;
    }

    /* On cree la victime en tete de la liste du vehicule */
    victime = malloc(sizeof(Victime));
    if (victime == NULL)
    {
        return 0;
    }

    if (donnees.annee_naissance <= 0 || donnees.annee_naissance > donnees.annee)
    {
        victime->age = -1; /* age inconnu */
    }
    else
    {
        victime->age = (short)(donnees.annee - donnees.annee_naissance);
    }

    victime->type_usager = (unsigned char)donnees.type_usager;
    victime->genre = (unsigned char)donnees.genre;
    victime->gravite = (unsigned char)donnees.gravite;
    victime->suivant = vehicule->victimes;
    vehicule->victimes = victime;

    return 1;
}


/* Insere une ligne du CSV dans l'AVL (erreur = 1 si l'allocation ne marche pas) */
Accident *avl_inserer(Accident *racine, DonneesCSV donnees, int *erreur)
{
    long long cle = creer_cle(donnees.annee, donnees.identifiant_accident);

    /* Place vide : on cree le noeud de l'accident */
    if (racine == NULL)
    {
        racine = malloc(sizeof(Accident));
        if (racine == NULL)
        {
            *erreur = 1;
            return NULL;
        }

        racine->cle = cle;
        racine->hauteur = 1;
        racine->vehicules = NULL;
        racine->gauche = NULL;
        racine->droite = NULL;

        if (ajouter_victime(racine, donnees) == 0)
        {
            *erreur = 1;
        }

        return racine;
    }

    if (cle < racine->cle)
    {
        racine->gauche = avl_inserer(racine->gauche, donnees, erreur);
    }
    else if (cle > racine->cle)
    {
        racine->droite = avl_inserer(racine->droite, donnees, erreur);
    }
    else
    {
        /* L'accident existe deja : on ajoute juste la victime */
        if (ajouter_victime(racine, donnees) == 0)
        {
            *erreur = 1;
        }
        return racine;
    }

    return equilibrer(racine);
}


/* Cherche un accident par sa cle (NULL si absent) */
Accident *avl_chercher(Accident *racine, long long cle)
{
    while (racine != NULL && racine->cle != cle)
    {
        if (cle < racine->cle)
        {
            racine = racine->gauche;
        }
        else
        {
            racine = racine->droite;
        }
    }

    return racine;
}


/* ---------- Affichage ---------- */

static const char *texte_genre(int genre)
{
    if (genre == 1)
    {
        return "masculin";
    }
    if (genre == 2)
    {
        return "feminin";
    }
    return "non releve";
}


static const char *texte_usager(int type_usager)
{
    if (type_usager == 1)
    {
        return "conducteur";
    }
    if (type_usager == 2)
    {
        return "passager";
    }
    if (type_usager == 3)
    {
        return "pieton";
    }
    return "autre";
}


static const char *texte_gravite(int gravite)
{
    if (gravite == 1)
    {
        return "indemne";
    }
    if (gravite == 2)
    {
        return "tue";
    }
    if (gravite == 3)
    {
        return "blesse grave";
    }
    if (gravite == 4)
    {
        return "blesse leger";
    }
    return "inconnue";
}


/* Affiche le recapitulatif d'un accident */
void afficher_accident(Accident *accident)
{
    Vehicule *vehicule;
    Victime *victime;

    printf("\nAccident %lld\n", accident->cle);

    vehicule = accident->vehicules;
    while (vehicule != NULL)
    {
        printf("\n  Vehicule %d (type de trajet : %d)\n",
               vehicule->identifiant, vehicule->type_trajet);

        victime = vehicule->victimes;
        while (victime != NULL)
        {
            if (victime->age < 0)
            {
                printf("    - age inconnu");
            }
            else
            {
                printf("    - %d ans", victime->age);
            }

            printf(", %s, %s, gravite : %s\n",
                   texte_usager(victime->type_usager),
                   texte_genre(victime->genre),
                   texte_gravite(victime->gravite));

            victime = victime->suivant;
        }

        vehicule = vehicule->suivant;
    }
}


/* ---------- Liberation ---------- */

/* Libere tout l'AVL, avec ses vehicules et ses victimes */
void liberer_avl(Accident *racine)
{
    Vehicule *vehicule;
    Vehicule *vehicule_suivant;
    Victime *victime;
    Victime *victime_suivante;

    if (racine == NULL)
    {
        return;
    }

    liberer_avl(racine->gauche);
    liberer_avl(racine->droite);

    vehicule = racine->vehicules;
    while (vehicule != NULL)
    {
        victime = vehicule->victimes;
        while (victime != NULL)
        {
            victime_suivante = victime->suivant;
            free(victime);
            victime = victime_suivante;
        }

        vehicule_suivant = vehicule->suivant;
        free(vehicule);
        vehicule = vehicule_suivant;
    }

    free(racine);
}


/* ---------- Programme du mode CRASH_DATA ---------- */

/* Lit un entier au clavier ; renvoie -1 en cas d'erreur */
static int lire_entier(void)
{
    char tampon[64];
    int valeur;

    if (fgets(tampon, sizeof(tampon), stdin) == NULL)
    {
        return -2;
    }

    if (sscanf(tampon, "%d", &valeur) != 1 || valeur < 0)
    {
        return -1;
    }

    return valeur;
}

void crash_data_run(FILE *fichier)
{
    Accident *racine = NULL;
    Accident *trouve;
    DonneesCSV donnees;
    int resultat;
    int erreur = 0;
    int annee;
    int identifiant;

    /* On range toutes les lignes du fichier dans l'AVL */
    while ((resultat = lire_ligne_csv(fichier, &donnees)) != 0)
    {
        if (resultat < 0)
        {
            continue; /* ligne mal formee : on l'ignore */
        }

        /* La cle suppose un collision_id de 8 chiffres maximum */
        if (donnees.identifiant_accident < 0 || donnees.identifiant_accident >= 100000000)
        {
            continue;
        }

        racine = avl_inserer(racine, donnees, &erreur);

        if (erreur == 1)
        {
            printf("Erreur : memoire insuffisante.\n");
            return;
        }
    }

    annee = -1;
    while (annee != 0)
    {
        printf("\nAnnee de l'accident (0 pour quitter) : ");
        annee = lire_entier();

        if (annee == -2)
        {
            annee = 0; /* plus rien a lire : on quitte */
        }
        else if (annee == -1)
        {
            printf("Annee invalide.\n");
        }
        else if (annee > 0)
        {
            printf("Identifiant de l'accident (collision_id) : ");
            identifiant = lire_entier();

            if (identifiant == -2)
            {
                annee = 0;
            }
            else if (identifiant == -1)
            {
                printf("Identifiant invalide.\n");
            }
            else
            {
                trouve = avl_chercher(racine, creer_cle(annee, identifiant));

                if (trouve == NULL)
                {
                    printf("Aucun accident ne correspond a cette recherche.\n");
                }
                else
                {
                    afficher_accident(trouve);
                }
            }
        }
    }

    printf("Au revoir ! (VEILLEZ A ROULER DOUCEMENT!!!)\n");
    liberer_avl(racine);
}

