#include<stdio.h>
#include<string.h>
#include<stdlib.h>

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

#define Max_Ligne 100 // le maximum de charactère qu'une ligne peu contenir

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

int main(){
	FILE* f = NULL;
	f = fopen("petite_data.csv", "r");
	if (f == NULL){
		printf("ouverture fichier impossible\n");
		exit(1);
	}

	int annee;
    int type;
    int genre;
    int birth;
    Age_data AgeData;
    ChainAge* CAge = NULL;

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
    		birth = atoi(token);
            }
            col++;
            token = strtok(NULL, ";");
        }
        AgeData = initialisation(AgeData, birth, annee, type, genre);
        CAge = ajout_Fin(CAge, AgeData);
    }
    
    //demander à l'utilisateur ce qu'il veut voir comme stat
    ChainonData* StatAge;
    int fin;
    int val; // choix age
    int tg; // type ou genre
    int tout;
    int cpp; // conducteur passager ou pieton
    int toug;
    int fhn; // femme homme ou non-ref
    int comp;
    ChainAge* pa;
    do{
	do{
   	    printf("De quel âge souhaitez vous voir les statistiques?\n");
            scanf("%d", &val);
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
			scanf("%d", &tg);
			if (((tg != 1) && (tg != 2)) && (tg != 3)){
				printf("Entrer une des valeurs demandé\n");
			}
		}while(((tg != 1) && (tg != 2)) && (tg != 3));
		
		if (tg == 1){ //type
			printf("Voulez vous voir les statistique de tous les types d'usagers ?\n0 : Oui    1 : Non\n");
			do{
				scanf("%d", &tout);
				if ((tout != 0) && (tout != 1)){
					printf("Entrer une des valeurs demandé\n");
				}
			}while((tout != 0) && (tout != 1));
			if (tout == 0){
				printf("Parmis les personnes accidentés de %d ans :\n", val);
                printf("%f pourcents sont des conducteurs\n", sco);
                printf("%f pourcents sont des passagers\n", spa);
                printf("%f pourcents sont des pietons\n", spe);
			}
			else{
				printf("Dequels type d'usagers voulez-vous les statistiques ?\n");
				do{
					printf("Entrer 1 pour les conducteurs, 2 pour les passagers et 3 pour les pietons\n");
					scanf("%d", &cpp);
					if (((cpp != 1) && (cpp != 2)) && (cpp != 3)){
						printf("Entrer une des valeurs demandé\n");
					}	
				}while(((cpp != 1) && (cpp != 2)) && (cpp != 3));
                printf("Parmis les personnes accidentés de %d ans : \n", val);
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
			printf("Voulez vous voir les statistique pour chacun des genre ?\n0 : Oui    1 : Non\n");
			do{
				scanf("%d", &toug);
				if ((toug != 0) && (toug != 1)){
					printf("Entrer une des valeurs demandé\n");
				}
			}while((toug != 0) && (toug != 1));
			if (toug == 0){
				printf("Parmis les personnes accidentés de %d ans :\n", val);
                printf("%f pourcents sont des femmes\n", sfe);
                printf("%f pourcents sont des hommes\n", sho);
                printf("%f pourcents n'ont pas référencés leur genre\n", snr);
			}
			else{
				printf("Dequels genre voulez-vous les statistiques ?\n");
				do{
					printf("Entrer 1 pour les femmes, 2 pour les hommes et 3 pour ceux non-référencés\n");
					scanf("%d", &fhn);
					if (((fhn != 1) && (fhn != 2)) && (fhn != 3)){
						printf("Entrer une des valeurs demandé\n");
					}	
				}while(((fhn != 1) && (fhn != 2)) && (fhn != 3));
                printf("Parmis les personnes accidentés de %d ans :\n", val);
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
    			printf("Dequels type d'usagers voulez-vous les statistiques ?\n");
    			do{
        			printf("Entrer 1 pour les conducteurs, 2 pour les passagers et 3 pour les pietons\n");
        			scanf("%d", &cpp);
        			if ((cpp < 1) || (cpp > 3)){
           				printf("Entrer une des valeurs demandé\n");
        			}
    			}while((cpp < 1) || (cpp > 3));
    			printf("Dequels genre voulez-vous les statistiques ?\n");
    			do{
        			printf("Entrer 1 pour les femmes, 2 pour les hommes et 3 pour ceux non-référencés\n");
        			scanf("%d", &fhn);
       				if ((fhn < 1) || (fhn > 3)){
            				printf("Entrer une des valeurs demandé\n");
        			}
    			}while((fhn < 1) || (fhn > 3));
    			printf("Parmis les personnes accidentés de %d ans :\n", val);
    			if ((cpp == 1) && (fhn == 1)){
        			printf("%f pourcents sont des femmes qui conduisaient\n", pourcentage(StatAge, 1, 2));
    			}
    			else if ((cpp == 1) && (fhn == 2)){
        			printf("%f pourcents sont des hommes qui conduisaient\n", pourcentage(StatAge, 1, 1));
    			}
    			else if ((cpp == 1) && (fhn == 3)){
        			printf("%f pourcents n'ont pas leurs genre référencés et conduisait\n", pourcentage(StatAge, 1, 3));
    			}
    			else if ((cpp == 2) && (fhn == 1)){
       				printf("%f pourcents sont des femmes qui etait passagères d'une voiture\n", pourcentage(StatAge, 2, 2));
    			}
    			else if ((cpp == 2) && (fhn == 2)){
        			printf("%f pourcents sont des hommes qui etait passages d'une voiture\n", pourcentage(StatAge, 2, 1));
    			}
    			else if ((cpp == 2) && (fhn == 3)){
        			printf("%f pourcents n'ont pas leurs genre référencés et etait passages d'une voiture\n", pourcentage(StatAge, 2, 3));
    			}
    			else if ((cpp == 3) && (fhn == 1)){
        			printf("%f pourcents sont des femmes qui etait pietonnes\n", pourcentage(StatAge, 3, 2));
    			}
    			else if ((cpp == 3) && (fhn == 2)){
        			printf("%f pourcents sont des hommes qui etait pietons\n", pourcentage(StatAge, 3, 1));
    			}
    			else{
        			printf("%f pourcents n'ont pas leurs genre référencés et etait pietons\n", pourcentage(StatAge, 3, 3));
    			}
		}
        printf("Souhaitez vous voir une autres statistiques ?\n0 : Oui    1 : Non\n");
        do{	
			scanf("%d", &fin);
			if ((fin != 0) && (fin != 1)){
				printf("Entrer une des valeurs demandé\n");
			}
		}while((fin != 1) && (fin != 0));
    }while(fin != 1);
	printf("Au plaisir d'avoir pu vous aider ! Bonne journée\n");
	fclose(f);
return 0;
}
