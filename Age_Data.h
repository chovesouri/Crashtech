#ifndef AGE_DATA_H
#define AGE_DATA_H

#define Max_Ligne 500 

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

Age_data initialisation(Age_data a, int naissance, int mort, int type, int genre){

ChainonData* creation_chainon(Age_data a){

ChainAge* creerChaine(ChainonData* a){

ChainAge* ajout_Fin(ChainAge* f, Age_data a){

float pourcentage(ChainonData* p, int type, int genre){

ChainAge* LectureDonnee(const char * nomFichier, ChainAge* a){

int lire_entier(void){

void liberer(ChainAge* a){

#endif
