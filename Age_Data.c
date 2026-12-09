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

#define Max_Ligne 100 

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
