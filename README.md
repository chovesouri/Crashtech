# CrashTech

Programme en C qui permet d'observer des statistiques sur les accidents de la route
survenus en France entre 2005 et 2024, à partir d'un fichier CSV de l'ONISR.

Projet de Préing2 (CY Tech), année 2026-2027.

**Auteurs :** Plume Peschet, Yoan Pachis, Ménélik Renaud--Mouriaux (trinôme : trinome_SUP_H)

## Compilation

```
make          # compile et produit l'exécutable ./crashTech
make clean    # supprime les fichiers .o et l'exécutable
```

## Exécution

Le programme attend **deux arguments** : le mode de traitement, puis le fichier de données.

```
./crashTech <MODE> <fichier.csv>
```

| Mode         | Structure utilisée                    | État                                        |
|--------------|---------------------------------------|---------------------------------------------|
| `YEAR_DATA`  | tableau statique                      | terminé (`vehicle_id` numérique uniquement) |
| `CRASH_DATA` | AVL + listes chaînées                 | terminé (`vehicle_id` numérique uniquement) |
| `AGE_DATA`   | liste chaînée de listes chaînées      | terminé, sauf la pyramide des âges |

## Utilisation

### Mode YEAR_DATA

```
./crashTech YEAR_DATA data.csv
```

Après le chargement, un menu demande l'année à consulter (entre 2005 et 2024).
Pour l'année choisie, le programme affiche :

- le nombre total d'accidents ;
- le nombre d'indemnes, de tués, de blessés graves et de blessés légers.

On peut consulter autant d'années que l'on souhaite. Saisir `0` pour quitter.

### Mode AGE_DATA

```
./crashTech AGE_DATA data.csv
```

**La pyramide des âges demandée dans le sujet n'a pas été réalisée** : les statistiques se
consultent un âge à la fois.

La partie AGE_DATA crée une liste chainée (A) pointant sur une autre liste chainée(B) pointant elle-même vers une structure Age_Data qui prend en paramètre trois entier : l’âge (année de l’accident – année de naissance), le genre et le type d’usagers qui sont récupérées en parcourant le fichier .csv fournit. 
```
typedef struct age_data{
	int age;
	int type;
	int genre;
}Age_data;

typedef struct chainonData{// chaine des données
	Age_data elm;
	struct chainonData* suiv;
}ChainonData;

typedef struct chainAge{// chaine de la chaine des données
	ChainonData* elmt;
	struct chainAge* suivt;
}ChainAge;
```
Ce concept de « double chaine » permet à ce que chaque chainon de la chaine A correspondent à une chaine B d’un unique âge. Cela nous permettra d’obtenir une chaine B contenant tous les Age_Data d’un même âge. 
Après initialisation des chaines, il sera possible a l’utilisateurs de demander trois sortes de statistique en fonction de l’âge : le type d’usagers, le genre et une composition des deux (exemple : la proportion de tel type étant de tel genre pour l’âge choisis)
L’utilisateurs devra tout d’abord choisir l’âge pour lequel il veut les statistiques, si celui-ci n’est pas dans les données alors il devra en choisir un autre. 

Suite à ça, il sera demandé à l’utilisateur, la sorte de statistique qu’il souhaite voir. 
```
"souhaitez-vous voir les statistiques du type, du genre ou une composition des informations des usagers ?"
"Tapez 1 pour le type, 2 pour le genre, 3 pour une composition"
```
Si l’utilisateur choisit le genre ou le type d’usager, il sera possible d’afficher les pourcentages de toutes les types/genres (selon le choix) ou bien de spécifier quel type/genre l’intéresse.
```
"Voulez vous voir les statistique de tous les types/genres d'usagers ?
0 : Oui    1 : Non"
```
Pour la composition de statistique l’utilisateur devra spécifier le typer et le genre qui l’intéresse.
Après avoir obtenue la statistique demandé, l’utilisateur peut demander à voir une autre statistique ou bien à arrêter ce mode ci. 
```
Souhaitez vous voir une autres statistiques ?0 : Oui    1 : Non"
```
Si l’utilisateur souhaite voir une autre statistique dans le mode AGE_DATA, toutes les informations concernant la statistiques souhaité seront demandé de nouveau.

### Mode CRASH_DATA

```
./crashTech CRASH_DATA data.csv
```

Le programme charge tous les accidents dans un arbre AVL, puis demande l'année et
l'identifiant (`collision_id`) d'un accident, séparés par un espace :

```
Entrez l'annee (ex: 2005) et l'ID d'accident (ex: 1) [0 0 pour quitter] : 2005 1
```

Il affiche les véhicules impliqués (identifiant et motif du trajet) et, pour chacun, ses
victimes (âge, genre, type d'usager et gravité). Si aucun accident ne correspond, le
programme l'indique. Saisir `0 0` pour quitter.

## Format du fichier de données

Fichier CSV, colonnes séparées par des points-virgules, **une ligne par victime**,
avec une ligne d'en-tête :

```
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
2005;00000001;1;1;1;4;1;1976;1
```

| Colonne        | Signification                                                 |
|----------------|---------------------------------------------------------------|
| `year`         | année de l'accident (2005 à 2024)                             |
| `collision_id` | identifiant de l'accident                                     |
| `vehicle_id`   | identifiant du véhicule (nombre entier, voir les limitations) |
| `location`     | place de la victime (1 conducteur, 2 passager avant, 10 piéton...) |
| `user_type`    | 1 conducteur, 2 passager, 3 piéton                            |
| `severity`     | 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger              |
| `gender`       | 1 masculin, 2 féminin, autre si non relevé                    |
| `birth_year`   | année de naissance                                            |
| `purpose`      | motif du trajet (0/-1 non renseigné, 1 à 5 motifs, 6+ autres) |

## Limitations connues

- **Pyramide des âges** : non réalisée (mode `AGE_DATA`).
- **Identifiant de véhicule** : `YEAR_DATA` et `CRASH_DATA` n'acceptent qu'un `vehicle_id`
  entier. Un identifiant contenant des lettres (`A01`, `B02`, comme dans l'exemple du
  sujet) est rejeté comme ligne invalide.
- **Lignes mal formées** : `AGE_DATA` ne les signale pas, et un champ vide décale la
  lecture des colonnes suivantes.
- **Fichier sans données** : `AGE_DATA` redemande un âge sans fin (quitter avec `Ctrl+D`
  ou `Ctrl+C`).
- La première ligne du fichier doit être la ligne d'en-tête.
- L'identifiant d'accident doit être inférieur à 1 000 000 000.

## Gestion des erreurs

En cas de fichier introuvable, de mode inconnu ou de ligne mal formée (`YEAR_DATA` et
`CRASH_DATA`), le programme affiche un message d'erreur et s'arrête avec le code 1.
