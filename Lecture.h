#ifndef LECTURE_H
#define LECTURE_H


typedef struct {
    int annee;
    int collision_id;
    int vehicule_id;
    int localisation;
    int utilisateur_type;
    int severite;
    int genre;
    int annee_naissance;
    int but;
} Ligne;


int analyserLigne(const char *texte, Ligne *a);

#endif
