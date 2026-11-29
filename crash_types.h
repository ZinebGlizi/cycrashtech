
#define CRASH_TYPES_H

#define YEAR_MIN 2005
#define YEAR_MAX 2024
#define NB_YEARS 20

typedef struct
{
    int year;
    int collision_id;
    char vehicle_id[8];
    int location;
    int user_type;   // 1 conducteur, 2 passager, 3 pieton
    int severity;    // 1 indemne, 2 tue, 3 blesse grave, 4 blesse leger
    int gender;      // 1 masculin, 2 feminin
    int birth_year;
    int purpose;
} CrashLine;


