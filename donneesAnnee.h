#ifndef DONNEES_ANNEE_H
#define DONNEES_ANNEE_H

#define NB_ANNEES 20

typedef struct {
    int nbAccidents;
    int nbIndemnes;
    int nbTues;
    int nbBlessesGraves;
    int nbBlessesLegers;
} StatsAnnee;

int chargerDonneesAnnee(const char *nomFichier, StatsAnnee stats[]);

#endif
void ajouterVictime(Vehicule *v, const Ligne *l);
#include "Lecture.h"
