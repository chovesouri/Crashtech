#include <stdio.h>
#include "Lecture.h"

/*Decoupe une ligne du fichier en 9 critere*/
int analyserLigne(const char *texte, Ligne *a) {
    int nb;

    if (texte == NULL || a == NULL) {
        return 0;
    }

    nb = sscanf(texte, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                &a->annee, &a->collision_id, &a->vehicule_id,
                &a->localisation, &a->utilisateur_type, &a->severite,
                &a->genre, &a->annee_naissance, &a->but);

    return nb == 9;
}
