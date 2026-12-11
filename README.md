# cycrashtech# crashTech - Statistiques sur les accidents de la route (2005-2024)

Projet de programmation C - pré-ING2 - CY Tech - 2026-2027

**Binôme :** Zineb GLIZI et Maria TAZI

Programme en C qui lit un fichier CSV de l'ONISR (accidents corporels de la circulation en France) et affiche des statistiques selon trois modes de traitement. Une ligne du fichier correspond à **une personne impliquée**, pas à un accident : un accident à six personnes occupe six lignes.

## Contenu du dépôt

| Fichier | Rôle |
|---|---|
| `main.c` | Lecture des arguments, ouverture du fichier et choix du mode |
| `csv.c` / `csv.h` | Lecture et découpage d'une ligne du CSV |
| `year_data.c` / `year_data.h` | Mode `YEAR_DATA` (tableau statique) |
| `age_data.c` / `age_data.h` | Mode `AGE_DATA` (liste chaînée) - réalisé |
| `crash_data.c` / `crash_data.h` | Mode `CRASH_DATA` (AVL et listes chaînées imbriquées) |
| `Makefile` | Compilation et nettoyage |

## Compilation

Prérequis : GCC et Make.

**Placez-vous dans le dossier contenant le fichier `Makefile`, puis exécutez :**

```bash
make
```

Cette commande compile automatiquement les fichiers C et crée l'exécutable `cycrashtech`.

Pour supprimer l'exécutable généré :

```bash
make clean
```

Pour recompiler le projet après avoir effectué des modifications :

```bash
make clean
make
```

## Exécution

La commande générale est :

```bash
./cycrashtech MODE fichier.csv
```

Les deux arguments sont obligatoires.

`MODE` peut prendre l'une des trois valeurs suivantes :
- `YEAR_DATA`
- `AGE_DATA`
- `CRASH_DATA`

Si un argument manque, si le mode n'existe pas ou si le fichier est introuvable, le programme affiche un message d'erreur et s'arrête.

Format attendu du CSV (séparateur `;`, première ligne = en-tête, ignorée) :

```text
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
2005;00000001;1;1;1;4;1;1976;1
```

## Utilisation des trois modes

### YEAR_DATA - statistiques par année

```bash
./cycrashtech YEAR_DATA data.csv
```

Après lecture du fichier, le programme demande une année entre 2005 et 2024 et affiche : le nombre d'accidents, puis le nombre d'indemnes, de tués, de blessés graves et de blessés légers.

On peut consulter autant d'années que l'on veut ; taper `0` quitte le programme.

### AGE_DATA - pyramide des âges

```bash
./cycrashtech AGE_DATA data.csv
```

Le programme pose deux questions :

1. **Type d'usager** : `0` tous, `1` conducteurs, `2` passagers, `3` piétons.
2. **Genre** : `0` hommes et femmes (pyramide à deux côtés : hommes à gauche, femmes à droite), `1` hommes seulement, `2` femmes seulement.

Les filtres se combinent : par exemple type `3` + genre `2` affiche la répartition par âge des femmes piétonnes.

Chaque âge est affiché avec son pourcentage et une barre `#`. Les personnes dont l'année de naissance est inconnue ne sont pas comptées.

### CRASH_DATA - recherche d'un accident

```bash
./cycrashtech CRASH_DATA data.csv
```

Le programme demande l'année puis le `collision_id` (par exemple `2005` puis `1`).

Il affiche alors chaque véhicule de l'accident avec son type de trajet, et pour chaque véhicule la liste de ses victimes (âge, type d'usager, genre, gravité).

Si aucun accident ne correspond, un message l'indique. Taper `0` à la question de l'année quitte le programme.

## Structures de données

- **YEAR_DATA** : tableau statique de 20 cases (une par année). Un tableau mémorise les `collision_id` déjà comptés, ce qui permet de compter correctement les accidents même si le fichier est mélangé.
- **AGE_DATA** : liste chaînée triée par âge croissant, un maillon par âge, avec un petit tableau de compteurs `[genre][type d'usager]`.
- **CRASH_DATA** : AVL dont la clé est `année * 100000000 + collision_id` (ex. `200500000001`). Chaque nœud contient une liste chaînée de véhicules, chaque véhicule contenant une liste chaînée de victimes.

## Limites connues

- Aucun des bonus proposés n'est implémenté.
- Les lignes mal formées du CSV sont ignorées sans message.
- `AGE_DATA` répond à une seule requête par exécution.
- `CRASH_DATA` garde tout le fichier en mémoire.

Détails dans le rapport PDF.
