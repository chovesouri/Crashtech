#ifndef DONNEES_CRASH_H  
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
#define DONNEES_CRASH_H
