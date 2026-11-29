

#include <stdio.h>
#include <stdlib.h>
#include "csv_reader.h"

int read_crash_line(FILE *file, CrashLine *line)
{
    char text[256];
    int nb_fields;

    if (fgets(text, 256, file) == NULL)
    {
        return 0; // fin du fichier
    }

    // les colonnes sont separees par des ;
    nb_fields = sscanf(text, "%d;%d;%7[^;];%d;%d;%d;%d;%d;%d",
                       &line->year, &line->collision_id, line->vehicle_id,
                       &line->location, &line->user_type, &line->severity,
                       &line->gender, &line->birth_year, &line->purpose);

    if (nb_fields != 9)
    {
        printf("Erreur : ligne mal formee : %s", text);
        exit(1);
    }
    if (line->year < YEAR_MIN || line->year > YEAR_MAX)
    {
        printf("Erreur : annee %d en dehors de %d-%d\n", line->year, YEAR_MIN, YEAR_MAX);
        exit(1);
    }
    return 1;
}
