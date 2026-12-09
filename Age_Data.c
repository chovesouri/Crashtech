#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "Age_Data.h"

typedef struct age_data{
	int age;//mort-naissance
	int type;
	int genre;
}Age_data;

typedef struct chainonData{// chaine des données
	Age_data elm;
	struct chainonData* suiv;
}ChainonData;

typedef struct chainAge{// chaine de la chaine des données
	ChainonData* elmt;
	struct chainAge* suivt;
}ChainAge;

#define Max_Ligne 500 // le maximum de charactère qu'une ligne peu contenir

Age_data initialisation(Age_data a, int naissance, int mort, int type, int genre){
	a.age = mort-naissance;
	a.type = type;
	a.genre = genre;
return a;
}

ChainonData* creation_chainon(Age_data a){//creée un chainon contenant les data
	ChainonData* c = malloc(sizeof(ChainonData));
	if(c == NULL){
		exit(1);
	}
	c->suiv = NULL;
	c->elm = a;
return c;
}

ChainAge* creerChaine(ChainonData* a){//crée un chainon contenant les chainons contenant les data
	ChainAge* c = malloc(sizeof(ChainAge));
	if(a == NULL){
		exit(1);
	}
	if(c == NULL){
		exit(1);
	}
	c->suivt = NULL;
	c->elmt = a;
return c;
}

ChainAge* ajout_Fin(ChainAge* f, Age_data a){
    ChainonData* c = creation_chainon(a);
    if (f == NULL) return creerChaine(c);

    ChainAge* p = f;
    while (p->elmt->elm.age != a.age && p->suivt != NULL) {
        p = p->suivt;
    }
    if (p->elmt->elm.age == a.age) {
        ChainonData* q = p->elmt;
        while (q->suiv != NULL) q = q->suiv;
        q->suiv = c;
    } else {
        p->suivt = creerChaine(c);
    }
    return f;
}

float pourcentage(ChainonData* p, int type, int genre){
    int n = 0, total = 0;
    for (; p != NULL; p = p->suiv) {
        int g = (p->elm.genre == 1 || p->elm.genre == 2) ? p->elm.genre : 3;
        if ((type == 0 || p->elm.type == type) && (genre == 0 || g == genre)) n++;
        total++;
    }
    return total ? 100.0f * n / total : 0;
}

ChainAge* LectureDonnee(const char * nomFichier, ChainAge* a){
	FILE* f = NULL;
	f = fopen(nomFichier, "r");
	if (f == NULL){
		printf("ouverture fichier impossible\n");
		exit(1);
	}
	int annee;
        int type;
        int genre;
        int naissance;
        annee = type = genre = naissance = 0;
	Age_data AgeData;
	char ligne[Max_Ligne];
        fgets(ligne, sizeof(ligne), f);
	while (fgets(ligne, sizeof(ligne), f) != NULL) {
            ligne[strcspn(ligne, "\r\n")] = '\0';

            int col = 1;
            char *token = strtok(ligne, ";");
            while (token != NULL) {
                if (col == 1){
   		    annee = atoi(token);
	        }
	        else if (col == 5){
    		    type = atoi(token);
	        }
                else if (col == 7){
    		    genre = atoi(token);
                }
                else if (col == 8){
    		    naissance = atoi(token);
                }
                col++;
                token = strtok(NULL, ";");
            }
            AgeData = initialisation(AgeData, naissance, annee, type, genre);
            a = ajout_Fin(a, AgeData);
        }
        fclose(f);
return a;
}

int lire_entier(void){
    char buffer[100];
    char *fin;

    while (1){
        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            exit(1); // fin de l'entrée (Ctrl+D)
        }
        long n = strtol(buffer, &fin, 10);

        // on tolère les espaces après le nombre
        while (*fin == ' ' || *fin == '\t') fin++;

        // valide : au moins un chiffre lu, et rien d'autre ensuite
        if (fin != buffer && (*fin == '\n' || *fin == '\0')){
            return (int)n;
        }
        printf("Veuillez entrer un nombre valide : ");
    }
}


void liberer(ChainAge* a){
    while (a != NULL){
        ChainAge* suivantA = a->suivt;
        ChainonData* d = a->elmt;
        while (d != NULL){
            ChainonData* suivantD = d->suiv;
            free(d);
            d = suivantD;
        }
        free(a);
        a = suivantA;
    }
}
