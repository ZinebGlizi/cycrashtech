#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    FILE *file;

    // utilisateur ne rajoute pas les 2 arg
    if (argc != 3)
    {
        printf("Il faut 2 arguments : ./crashTech MODE fichier.csv\n");
        printf("Exemple : ./crashTech YEAR_DATA data.csv\n");
        return 1;
    }

    if (strcmp(argv[1], "YEAR_DATA") != 0 && strcmp(argv[1], "AGE_DATA") != 0 && strcmp(argv[1], "CRASH_DATA") != 0) 
    {
        printf("Erreur : le mode %s n'existe pas\n", argv[1]);
        printf("Modes possibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    } // utilisateur entre le mauvais mode par exmple

    file = fopen(argv[2], "r"); // ouvrir fichier données
    if (file == NULL)
    {
        printf("Erreur : le fichier %s n'a pas pu etre ouvert\n", argv[2]);
        return 1;
    }

    // rajouter le code pour lire le fichier csv (colonnes separees par des ;)
    // YEAR_DATA (tableau statique)
    // AGE_DATA (liste chainee)
    // CRASH_DATA (AVL)

    printf("Mode %s : fichier %s ouvert\n", argv[1], argv[2]);

    fclose(file);
    return 0;
}
