
#include <stdio.h>
#include <stdlib.h>
#include "Lecture.h"
#include "donneesAnnee.h"

/* comparaison de deux cles (annee, collision_id) pour qsort */
static int comparerCles(const void *a, const void *b) {
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;
    return (x > y) - (x < y);
}

int chargerDonneesAnnee(const char *nomFichier, StatsAnnee stats[]) {
    
    char texte[256];
    Ligne l;
    int i;

    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].nbAccidents = 0;
        stats[i].nbIndemnes = 0;
        stats[i].nbTues = 0;
        stats[i].nbBlessesGraves = 0;
        stats[i].nbBlessesLegers = 0;
    }

    FILE *fichier = fopen(nomFichier, "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier ");
        return 0;
    }

    if (fgets(texte, 256, fichier) == NULL) { /*on fait tourner une fois fgets pour zapper la premiere ligne */
        printf("Erreur : fichier vide ");
        fclose(fichier);
        return 0;
    }

    /* cles (annee, collision_id) de toutes les lignes, pour compter les accidents distincts
       meme si le fichier est melange */
    long long *cles = NULL;
    int nbCles = 0;
    int nbIgnorees = 0;
    int capCles = 0;
    
    while (fgets(texte, 256, fichier) != NULL) {
        if (analyserLigne(texte, &l) == 0 || l.annee < 2005 || l.annee > 2024) {
            printf("Erreur : ligne invalide ");
            free(cles);
            fclose(fichier);
            return 0;
        }

        i = l.annee - 2005;   

        if (l.severite == 1) {
            stats[i].nbIndemnes++;
        } else if (l.severite == 2) {
            stats[i].nbTues++;
        } else if (l.severite == 3) {
            stats[i].nbBlessesGraves++;
        } else if (l.severite == 4) {
            stats[i].nbBlessesLegers++;
        } else {
            nbIgnorees++;   /* gravite 0 ou inconnue : victime non comptee dans les gravites */
        }

        if (nbCles == capCles) {
            if (capCles == 0) {
                capCles = 1024;
            } else {
                capCles = capCles * 2;
            }

            long long *tmp = realloc(cles, capCles * sizeof(long long));

            if (tmp == NULL) {
                fprintf(stderr, "Erreur : allocation memoire impossible\n");
                free(cles);
                fclose(fichier);
                return 0;
            }

            cles = tmp;
        }

        cles[nbCles++] = (long long)l.annee * 1000000000 + l.collision_id;
    }

    /* tri puis comptage des cles differentes : 1 cle distincte = 1 accident */
    qsort(cles, nbCles, sizeof(long long), comparerCles);

    for (int k = 0; k < nbCles; k++) {

        if (k > 0 && cles[k] == cles[k - 1]) {
            continue;
        }

        int annee = (int)(cles[k] / 1000000000) - 2005;

        stats[annee].nbAccidents++;
    }

    free(cles);

    if (nbIgnorees > 0) {
        fprintf(stderr, "Attention : %d ligne(s) avec une gravite inconnue (non comptees dans les gravites)\n", nbIgnorees);
    }

    fclose(fichier);
    return 1;
}
