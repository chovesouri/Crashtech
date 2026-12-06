#ifndef DONNEES_CRASH_H  
#define DONNEES_CRASH_H

#include "Lecture.h"
typedef struct victime {
    unsigned char age, type, gravite, genre;
    struct victime *suivant;
} Victime;

typedef struct vehicule {
    int id;
    signed char trajet;         
    Victime *victimes;
    struct vehicule *suivant;
} Vehicule;

typedef struct arbre {
    long long cle;               
    Vehicule *vehicules;
    struct arbre *fg;
    struct arbre *fd;
    signed char equilibre;
} Arbre;
Vehicule *trouverOuAjouterVehicule(Arbre *noeud, int id, int trajet);
void ajouterVictime(Vehicule *v, const Ligne *l);
long long Creationdelacle(int annee, int collision_id);
Arbre* recherche(Arbre* a, long long e);
void libererArbre(Arbre* a);
Arbre *chargerDonneesCrash(const char *nomFichier);
void afficherAccident(const Arbre *noeud);

#endif
