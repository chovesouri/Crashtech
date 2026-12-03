#include <stdio.h>
#include "Lecture.h"
#include "donneesAnnee.h"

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

   int dernier_collision_id = -1;
    int derniere_annee = -1;
    
    while (fgets(texte, 256, fichier) != NULL) {
        if (analyserLigne(texte, &l) == 0 || l.annee < 2005 || l.annee > 2024) {
            printf("Erreur : ligne invalide ");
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
            printf("Erreur : gravite non connue");
            fclose(fichier);
            return 0;
        }
       if (l.collision_id != dernier_collision_id || l.annee != derniere_annee) {
            stats[i].nbAccidents++;
            dernier_collision_id = l.collision_id;
            derniere_annee = l.annee;
        }
    }

    fclose(fichier);
    return 1;
}
