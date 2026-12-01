#include <stdio.h>
#include "lecture.h"
#include "donneesAnnee.h"

int chargerDonneesAnnee(const char *nomFichier, StatsAnnee stats[]) {
    char texte[256];
    Ligne l;
    int i;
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

}
