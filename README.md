# Crash Tech

Programme en C qui permet d'observer des statistiques sur les accidents de la route
survenus en France entre 2005 et 2024, à partir d'un fichier CSV de l'Observatoire
National Interministériel de la Sécurité Routière (ONISR).

Projet de pré-ING2 (CY Tech) - année 2026-2027.

**Auteurs :** _Prénom NOM_, _Prénom NOM_, _Prénom NOM_ (groupe de TD : _X_)

## Prérequis

- Un compilateur C compatible C99 (`gcc`)
- `make`
- Un système Linux, macOS ou WSL

## Compilation

```
make          # compile et produit l'exécutable ./crashTech
make clean    # supprime les fichiers .o et l'exécutable
```

## Utilisation

Le programme attend **deux arguments** : le mode de traitement, puis le fichier de données.

```
./crashTech <MODE> <fichier.csv>
```

| Mode         | Structure utilisée      | État                |
|--------------|-------------------------|---------------------|
| `YEAR_DATA`  | tableau statique        | terminé             |
| `CRASH_DATA` | AVL + listes chaînées   | terminé             |
| `AGE_DATA`   | liste chaînée           | _en cours / à compléter_ |

Exemples :

```
./crashTech YEAR_DATA data.csv
./crashTech CRASH_DATA data.csv
./crashTech AGE_DATA data.csv
```

En cas d'erreur (fichier introuvable, ligne mal formée, mode inconnu...), le programme
affiche un message explicite sur la sortie d'erreur et s'arrête avec le code 1.

### Mode YEAR_DATA

Après le chargement, un menu demande l'année à consulter (entre 2005 et 2024).
Pour l'année choisie, le programme affiche :

- le nombre total d'accidents ;
- le nombre d'indemnes, de tués, de blessés graves et de blessés légers.

On peut consulter autant d'années que l'on souhaite. Saisir `0` pour quitter.

### Mode CRASH_DATA

Le programme charge tous les accidents dans un arbre AVL, puis demande l'année et
l'identifiant (`collision_id`) d'un accident, séparés par un espace :

```
Entrez l'annee (ex: 2005) et l'ID d'accident (ex: 1) [0 0 pour quitter] : 2005 1
```

Il affiche alors les véhicules impliqués (identifiant et motif du trajet) et, pour chacun,
ses victimes (âge, genre, type d'usager et gravité). Si aucun accident ne correspond,
le programme l'indique. Saisir `0 0` pour quitter.

### Mode AGE_DATA

_À compléter quand le mode sera terminé : statistiques par âge (type d'usager et genre),
filtres possibles, affichage en pyramide des âges._

## Format du fichier de données

Fichier CSV, colonnes séparées par des points-virgules, **une ligne par victime**,
avec une ligne d'en-tête :

```
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
2005;00000001;1;1;1;4;1;1976;1
```

| Colonne        | Signification                                              |
|----------------|------------------------------------------------------------|
| `year`         | année de l'accident (2005 à 2024)                          |
| `collision_id` | identifiant de l'accident                                  |
| `vehicle_id`   | identifiant du véhicule (nombre entier)                    |
| `location`     | place de la victime (1 conducteur, 2 passager avant, 10 piéton...) |
| `user_type`    | 1 conducteur, 2 passager, 3 piéton                         |
| `severity`     | 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger           |
| `gender`       | 1 masculin, 2 féminin, autre si non relevé                 |
| `birth_year`   | année de naissance                                         |
| `purpose`      | motif du trajet (0/-1 non renseigné, 1 à 5 motifs, 6+ autres) |

## Organisation du code

| Fichier                     | Rôle                                                         |
|-----------------------------|--------------------------------------------------------------|
| `main.c`                    | analyse des arguments, menus des modes                       |
| `Lecture.c` / `Lecture.h`   | lecture et analyse d'une ligne du CSV (structure `Ligne`)    |
| `donneesAnnee.c` / `.h`     | mode `YEAR_DATA` : tableau de statistiques par année         |
| `donneesCrash.c` / `.h`     | mode `CRASH_DATA` : AVL des accidents, véhicules, victimes   |
| `Makefile`                  | compilation et nettoyage                                     |

Pour ajouter un module, l'ajouter aux listes `SRCS` et `HDRS` du `Makefile`.

## Choix techniques

- Mémoire : structures compactes (`unsigned char` pour l'âge, le type, le genre et la gravité ;
  `signed char` pour le motif du trajet et l'équilibre de l'AVL).
- Toutes les allocations dynamiques sont libérées avant la fin normale du programme
  (vérifié avec `valgrind --leak-check=full`).
- Un accident est identifié dans l'AVL par la clé `année * 1 000 000 000 + collision_id`.

## Limitations connues

- Le fichier doit respecter exactement le format ci-dessus ; une ligne mal formée,
  une année hors de 2005-2024 ou une cellule vide arrête le programme.
- `vehicle_id` doit être un nombre entier.
- Le comptage des accidents de `YEAR_DATA` suppose que les lignes d'un même accident
  sont consécutives dans le fichier.
- L'identifiant d'accident doit être inférieur à 1 000 000 000.
