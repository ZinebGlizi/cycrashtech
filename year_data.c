

#include <stdio.h>
#include <stdlib.h>
#include "crash_types.h"
#include "csv_reader.h"
#include "year_data.h"

typedef struct
{
    int accidents;      // nombre d'accidents differents
    int victims;        // nombre de victimes (lignes du fichier)
    int severity[5];    // 1 indemne, 2 tue, 3 grave, 4 leger (0 = inconnu)
    int *ids;           // tous les collision_id vus cette annee
    int id_count;
    int id_capacity;
} YearStats;

// Pour qsort : compare deux entiers
static int compare_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
    {
        return -1;
    }
    if (x > y)
    {
        return 1;
    }
    return 0;
}

// Ajoute un collision_id a la liste de l'annee
static void add_id(YearStats *year, int id)
{
    if (year->id_count == year->id_capacity)
    {
        year->id_capacity = year->id_capacity + 50000; // on agrandit le tableau
        year->ids = realloc(year->ids, year->id_capacity * sizeof(int));
        if (year->ids == NULL)
        {
            printf("Erreur : plus assez de memoire\n");
            exit(1);
        }
    }
    year->ids[year->id_count] = id;
    year->id_count = year->id_count + 1;
}

// Le fichier est dans le desordre, donc on trie les id puis on compte
// combien sont differents de celui d'avant.
static void count_accidents(YearStats *year)
{
    int i;

    if (year->id_count > 0)
    {
        qsort(year->ids, year->id_count, sizeof(int), compare_int);
        year->accidents = 1;
        for (i = 1; i < year->id_count; i++)
        {
            if (year->ids[i] != year->ids[i - 1])
            {
                year->accidents = year->accidents + 1;
            }
        }
    }
    free(year->ids);
}

static void show_year(int year_number, YearStats *year)
{
    printf("\n=== Annee %d ===\n", year_number);
    if (year->accidents == 0)
    {
        printf("Aucun accident cette annee-la\n\n");
        return;
    }
    printf("Accidents      : %d\n", year->accidents);
    printf("Victimes       : %d\n", year->victims);
    printf("Indemnes       : %d\n", year->severity[1]);
    printf("Tues           : %d\n", year->severity[2]);
    printf("Blesses graves : %d\n", year->severity[3]);
    printf("Blesses legers : %d\n\n", year->severity[4]);
}

void year_data_run(FILE *file)
{
    YearStats table[NB_YEARS] = {0};    // une case par annee
    CrashLine line;
    int i;
    int choice;
    int severity;

    printf("Lecture du fichier...\n");
    while (read_crash_line(file, &line))
    {
        YearStats *year = &table[line.year - YEAR_MIN];

        severity = line.severity;
        if (severity < 1 || severity > 4)
        {
            severity = 0;
        }
        year->victims = year->victims + 1;
        year->severity[severity] = year->severity[severity] + 1;
        add_id(year, line.collision_id);
    }

    for (i = 0; i < NB_YEARS; i++)
    {
        count_accidents(&table[i]);
    }

    // menu : on peut regarder autant d'annees qu'on veut
    choice = 1;
    while (choice != 0)
    {
        printf("Quelle annee ? (%d a %d, 0 pour quitter) : ", YEAR_MIN, YEAR_MAX);
        if (scanf("%d", &choice) != 1)
        {
            printf("\nEntree invalide, fin du programme\n");
            break;
        }
        if (choice >= YEAR_MIN && choice <= YEAR_MAX)
        {
            show_year(choice, &table[choice - YEAR_MIN]);
        }
        else if (choice != 0)
        {
            printf("Annee impossible : il n'y a que %d a %d\n", YEAR_MIN, YEAR_MAX);
        }
    }
}
