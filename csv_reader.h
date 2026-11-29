#ifndef CSV_READER_H
#define CSV_READER_H

#include <stdio.h>
#include "crash_types.h"

// Lit une ligne du fichier et remplit la structure.
// Retourne 1 si la ligne est bonne, 0 si on est a la fin du fichier.
// Arrete le programme si la ligne n'a pas le bon format.
int read_crash_line(FILE *file, CrashLine *line);
#endif

