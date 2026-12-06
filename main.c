#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Lecture.h"
#include "donneesAnnee.h"
#include "donneesCrash.h"
// #include "donneesAge.h" // À décommenter une fois votre module donneesAge.h prêt

void afficherUsage(const char *nomProgramme) {
    fprintf(stderr, "Usage: %s <MODE> <fichier.csv>\n", nomProgramme);
    fprintf(stderr, "MODES disponibles :\n");
    fprintf(stderr, "  YEAR_DATA  : Statistiques d'accidents par annee\n");
    fprintf(stderr, "  AGE_DATA   : Statistiques d'accidents par age/usager/genre\n");
    fprintf(stderr, "  CRASH_DATA : Recherche détaillée d'un accident (AVL)\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        afficherUsage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *mode = argv[1];
    const char *nomFichier = argv[2];

    // =========================================================================
    // MODE 1 : YEAR_DATA (Tableau statique)
    // =========================================================================
    if (strcmp(mode, "YEAR_DATA") == 0) {
        StatsAnnee stats[NB_ANNEES];

        printf("Chargement des donnees pour YEAR_DATA...\n");
        if (!chargerDonneesAnnee(nomFichier, stats)) {
            fprintf(stderr, "Erreur lors du chargement des donnees par annee.\n");
            return EXIT_FAILURE;
        }

        int annee;
        do {
            printf("\n=====================================\n");
            printf("         MENU 1 - YEAR_DATA\n");
            printf("=====================================\n");
            printf("Entrez l'annee a consulter (2005-2024) [0 pour quitter] : ");

            if (scanf("%d", &annee) != 1) {
                printf("Saisie invalide.\n");
                while (getchar() != '\n'); // Vider le buffer
                continue;
            }

            if (annee >= 2005 && annee <= 2024) {
                int idx = annee - 2005;
                printf("\n--- Statistiques pour l'annee %d ---\n", annee);
                printf("  Nombre total d'accidents : %d\n", stats[idx].nbAccidents);
                printf("  Nombre d'indemnes        : %d\n", stats[idx].nbIndemnes);
                printf("  Nombre de tues           : %d\n", stats[idx].nbTues);
                printf("  Nombre de blesses graves : %d\n", stats[idx].nbBlessesGraves);
                printf("  Nombre de blesses legers : %d\n", stats[idx].nbBlessesLegers);
            } else if (annee != 0) {
                printf("Annee hors limites (doit etre entre 2005 et 2024).\n");
            }
        } while (annee != 0);

        printf("Consultation YEAR_DATA terminee.\n");

    // =========================================================================
    // MODE 2 : AGE_DATA (Liste chainee)
    // =========================================================================
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        printf("Chargement des donnees pour AGE_DATA...\n");
        // Exemple d'appel une fois donneesAge.h prêt :
        // ChainAge *listeAges = chargerDonneesAge(nomFichier);
        // menuAgeData(listeAges);
        // libererListeAges(listeAges);

    // =========================================================================
    // MODE 3 : CRASH_DATA (Arbre AVL)
    // =========================================================================
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        printf("Chargement des donnees dans l'arbre AVL pour CRASH_DATA...\n");
        Arbre *racine = chargerDonneesCrash(nomFichier);

        if (racine == NULL) {
            fprintf(stderr, "Erreur : L'arbre AVL n'a pas pu etre charge.\n");
            return EXIT_FAILURE;
        }

        int annee, collision_id;
        int continuer = 1;

        while (continuer) {
            printf("\n=====================================\n");
            printf("         MENU 3 - CRASH_DATA\n");
            printf("=====================================\n");
            printf("Entrez l'annee (ex: 2005) et l'ID d'accident (ex: 1) [0 0 pour quitter] : ");

            if (scanf("%d %d", &annee, &collision_id) != 2) {
                printf("Saisie invalide.\n");
                while (getchar() != '\n'); // Vider le buffer
                continue;
            }

            if (annee == 0 && collision_id == 0) {
                continuer = 0;
            } else {
                long long cle = Creationdelacle(annee, collision_id);
                Arbre *resultat = recherche(racine, cle);

                if (resultat != NULL) {
                    afficherAccident(resultat);
                } else {
                    printf("\nAucun accident trouve pour l'annee %d et l'ID %d (Cle : %lld).\n",
                           annee, collision_id, cle);
                }
            }
        }

        libererArbre(racine);
        printf("Memoire liberee. Consultation CRASH_DATA terminee.\n");

    // =========================================================================
    // MODE INCONNU
    // =========================================================================
    } else {
        fprintf(stderr, "Erreur : Le mode '%s' est inconnu.\n", mode);
        afficherUsage(argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
