

#include <stdio.h>
#include <string.h>
#include "csv.h"
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"

int main(int argc, char *argv[])
{
    FILE *file;
    char header[256];

    if (argc != 3)
    {
        printf("Il faut 2 arguments : ./crashTech MODE fichier.csv\n");
        return 1;
    }
    if (strcmp(argv[1], "YEAR_DATA") != 0 && strcmp(argv[1], "AGE_DATA") != 0 && strcmp(argv[1], "CRASH_DATA") != 0)
    {
        printf("Erreur : le mode %s n'existe pas\n", argv[1]);
        return 1;
    }

    file = fopen(argv[2], "r");
    if (file == NULL)
    {
        printf("Erreur : le fichier %s n'a pas pu etre ouvert\n", argv[2]);
        return 1;
    }
    fgets(header, 256, file); // 1ere ligne = noms des colonnes

    if (strcmp(argv[1], "YEAR_DATA") == 0)
    {
        year_data_run(file);
    }
    else if (strcmp(argv[1], "AGE_DATA") == 0)
    {
        age_data_run(file);
    }
    else  {
        crash_data_run(file);
    }

    fclose(file);
    return 0;
}
