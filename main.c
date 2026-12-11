#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Lecture.h"
#include "donneesAnnee.h"
#include "donneesCrash.h"
#include "Age_Data.h"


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

    
    // MODE 1 : YEAR_DATA (Tableau statique)
   
    if (strcmp(mode, "YEAR_DATA") == 0) {
        StatsAnnee stats[NB_ANNEES];

        printf("Chargement des donnees pour YEAR_DATA...\n");
        if (!chargerDonneesAnnee(nomFichier, stats)) {
            fprintf(stderr, "Erreur lors du chargement des donnees par annee.\n");
            return EXIT_FAILURE;
        }

        int annee = -1;
       
        do {
            printf("\n=====================================\n");
            printf("         MENU 1 - YEAR_DATA\n");
            printf("=====================================\n");
            printf("Entrez l'annee a consulter (2005-2024) [0 pour quitter] : ");

          
            if (scanf("%d", &annee) != 1) {      
               if (feof(stdin)) {
               break;                        
               }
            printf("Saisie invalide.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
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

 
    // MODE 2 : AGE_DATA (Liste chainee)
  
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        printf("Chargement des donnees pour AGE_DATA...\n");
        printf("\n=====================================\n");
        printf("         MENU 2 - AGE_DATA\n");
        printf("=====================================\n");
            ChainAge* CAge = NULL;
    
            CAge = LectureDonnee(nomFichier, CAge);
    
            //demander à l'utilisateur ce qu'il veut voir comme stat
            ChainonData* StatAge;
            int fin;
            int val; // choix age
            int tg; // type ou genre
            int tout;
            int cpp; // conducteur passager ou pieton
            int toug;
            int fhn; // femme homme ou non-ref
            ChainAge* pa;
            do{
        	do{
           	    printf("De quel âge souhaitez vous voir les statistiques?\n");
                    val = lire_entier();
            	    pa = CAge;
            	    while (pa != NULL && pa->elmt->elm.age != val){
            	    	pa = pa->suivt;
            	    }
                    if (pa == NULL){
                    	printf("Pas de statistique pour cet age\n");
                    }
                }while (pa == NULL);
                StatAge = pa->elmt;
        		// calcul toute les stat
        	float sho = pourcentage(StatAge, 0, 1);
        	float sfe = pourcentage(StatAge, 0, 2);
        	float snr = pourcentage(StatAge, 0, 3);
        	float sco = pourcentage(StatAge, 1, 0);
        	float spa = pourcentage(StatAge, 2, 0);
        	float spe = pourcentage(StatAge, 3, 0);

        		printf("souhaitez-vous voir les statistiques du type, du genre ou une composition des informations des usagers ?\n");
        		do{
        			printf("Tapez 1 pour le type, 2 pour le genre, 3 pour une composition\n");	
        			tg = lire_entier();
        			if (((tg != 1) && (tg != 2)) && (tg != 3)){
        				printf("Entrez l'une des valeurs demandées\n");
        			}
        		}while(((tg != 1) && (tg != 2)) && (tg != 3));
		
        		if (tg == 1){ //type
        			printf("Voulez vous voir les statistiques de tous les types d'usagers ?\n0 : Oui    1 : Non\n");
        			do{
        				tout = lire_entier();
        				if ((tout != 0) && (tout != 1)){
        					printf("Entrez l'une des valeurs demandées\n");
        				}
        			}while((tout != 0) && (tout != 1));
        			if (tout == 0){
        				printf("Parmi les personnes accidentées de %d ans :\n", val);
                        printf("%f pourcents sont des conducteurs\n", sco);
                        printf("%f pourcents sont des passagers\n", spa);
                        printf("%f pourcents sont des pietons\n", spe);
        			}
        			else{
        				printf("De quels types d'usagers voulez-vous les statistiques ?\n");
        				do{
        					printf("Entrer 1 pour les conducteurs, 2 pour les passagers et 3 pour les pietons\n");
        					cpp = lire_entier();
        					if (((cpp != 1) && (cpp != 2)) && (cpp != 3)){
        						printf("Entrez l'une des valeurs demandées\n");
        					}	
        				}while(((cpp != 1) && (cpp != 2)) && (cpp != 3));
                        printf("Parmi les personnes accidentées de %d ans : \n", val);
        				if (cpp == 1){
        					printf("%f pourcents sont des conducteurs\n", sco);
        				}
        				else if (cpp == 2){
        					printf("%f pourcents sont des passagers\n", spa);
        				}
        				else{
        					printf("%f pourcents sont des pietons\n", spe);
        				}
        			};
        		}
        		if (tg == 2){ //genre
        			printf("Voulez vous voir les statistiques pour chacun des genres ?\n0 : Oui    1 : Non\n");
        			do{
        				toug = lire_entier();
        				if ((toug != 0) && (toug != 1)){
        					printf("Entrez l'une des valeurs demandées\n");
        				}
        			}while((toug != 0) && (toug != 1));
        			if (toug == 0){
        				printf("Parmi les personnes accidentées de %d ans :\n", val);
                        printf("%f pourcents sont des femmes\n", sfe);
                        printf("%f pourcents sont des hommes\n", sho);
                        printf("%f pourcents n'ont pas référencés leur genre\n", snr);
        			}
        			else{
        				printf("De quels genre voulez-vous les statistiques ?\n");
        				do{
        					printf("Entrer 1 pour les femmes, 2 pour les hommes et 3 pour ceux non-référencés\n");
        					fhn = lire_entier();
        					if (((fhn != 1) && (fhn != 2)) && (fhn != 3)){
        						printf("Entrez l'une des valeurs demandées\n");
        					}	
        				}while(((fhn != 1) && (fhn != 2)) && (fhn != 3));
                        printf("Parmi les personnes accidentées de %d ans :\n", val);
        				if (fhn == 1){
        					printf("%f pourcents sont des femmes\n", sfe);
        				}
        				else if (fhn == 2){
        					printf("%f pourcents sont des hommes\n", sho);
        				}
        				else{
        					printf("%f pourcents n'ont pas référencés leur genre\n", snr);
        				}
        			};
        		}
        		if (tg == 3){
            			printf("De quels types d'usagers voulez-vous les statistiques ?\n");
            			do{
                			printf("Entrer 1 pour les conducteurs, 2 pour les passagers et 3 pour les pietons\n");
                			cpp = lire_entier();
                			if ((cpp < 1) || (cpp > 3)){
                   				printf("Entrez l'une des valeurs demandées\n");
                			}
            			}while((cpp < 1) || (cpp > 3));
            			printf("De quels genre voulez-vous les statistiques ?\n");
            			do{
                			printf("Entrer 1 pour les femmes, 2 pour les hommes et 3 pour ceux non-référencés\n");
                			fhn = lire_entier();
               				if ((fhn < 1) || (fhn > 3)){
                    				printf("Entrez l'une des valeurs demandées\n");
                			}
            			}while((fhn < 1) || (fhn > 3));
            			printf("Parmi les personnes accidentées de %d ans :\n", val);
            			if ((cpp == 1) && (fhn == 1)){
                			printf("%f pourcents sont des femmes qui conduisaient\n", pourcentage(StatAge, 1, 2));
            			}
            			else if ((cpp == 1) && (fhn == 2)){
                			printf("%f pourcents sont des hommes qui conduisaient\n", pourcentage(StatAge, 1, 1));
            			}
            			else if ((cpp == 1) && (fhn == 3)){
                			printf("%f pourcents n'ont pas leurs genre référencés et conduisaient\n", pourcentage(StatAge, 1, 3));
            			}
            			else if ((cpp == 2) && (fhn == 1)){
               				printf("%f pourcents sont des femmes qui etaient passagères d'une voiture\n", pourcentage(StatAge, 2, 2));
            			}
            			else if ((cpp == 2) && (fhn == 2)){
                			printf("%f pourcents sont des hommes qui etaient passagers d'une voiture\n", pourcentage(StatAge, 2, 1));
            			}
            			else if ((cpp == 2) && (fhn == 3)){
                			printf("%f Les pourcentages n'ont pas leur genre renseigné et étaient des passagers d’une voiture\n", pourcentage(StatAge, 2, 3));
            			}
            			else if ((cpp == 3) && (fhn == 1)){
                			printf("%f pourcents sont des femmes qui etaient pietonnes\n", pourcentage(StatAge, 3, 2));
            			}
            			else if ((cpp == 3) && (fhn == 2)){
                			printf("%f pourcents sont des hommes qui etaient pietons\n", pourcentage(StatAge, 3, 1));
            			}
            			else{
                			printf("%f pourcents n'ont pas leurs genre référencés et etait pietons\n", pourcentage(StatAge, 3, 3));
            			}
        		}
                printf("Souhaitez vous voir une autre statistique ?\n0 : Oui    1 : Non\n");
                do{	
        			fin = lire_entier();
        			if ((fin != 0) && (fin != 1)){
        				printf("Entrez l'une des valeurs demandées\n");
        			}
        		}while((fin != 1) && (fin != 0));
            }while(fin != 1);
        	printf("Au plaisir d'avoir pu vous aider ! Bonne journée\n");
	
        	liberer(CAge);


    // MODE 3 : CRASH_DATA (Arbre AVL)
  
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
               if (feof(stdin)) {
               break;                        
               }
            printf("Saisie invalide.\n");
            int c;
            c = getchar();
			while (c != '\n' && c != EOF) {
   					 c = getchar();
			}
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

 
    // MODE INEXISTANT
 
    } else {
        fprintf(stderr, "Erreur : Le mode '%s' est inconnu.\n", mode);
        afficherUsage(argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
