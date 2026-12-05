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

ChainAge* ajout_Fin(ChainAge* f, Age_data a){// une chaine par age
	if (f == NULL){
	    return c = creation_chainon(a);
	}
    c = creation_chainon(a);
	ChainAge* p = f;
	while (p != NULL){
		if (p->elmt->elm.age == a.age){
			while(p->elmt->suiv != NULL){
				p->elmt = p->elmt->suiv;
			}
			p->elmt->suiv = c;
			return f;
		}
		else{
			p = p->suivt;
		}
	}
	p->suiv = creerChaine(c);
return f;
}

ChainonData* stat_femme(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if(p->elm->genre == 2){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
return c;
}

ChainonData* stat_homme(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if(p->elm->genre == 1){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
return c;
}

ChainonData* stat_nr(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if((p->elm->genre != 1) && (p->elm->genre != 2)){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
return c;
}

ChainonData* stat_conducteur(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if(p->elm->type == 1){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
	statc = (con/i)*100;
return c;
}

ChainonData* stat_passager(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if(p->elm->type == 2){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
return c;
}

ChainonData* stat_pieton(ChainonData* a){
	if(a == NULL){
		exit(1);
	}
	creerChaine c;
	ChainonData* p = a;
	while(p->suiv != NULL){
		if(p->elm->type == 3){
			c = creation_chainon(p->elm);
		}
		p = p->suiv;
	}
return c;
}

float stat(ChainonData* rech, ChainonData* orig){// chaine de la stat par rapport à la chaine d'origine
	if((orig == NULL)||(rech == NULL)){
		return 0;
	}
	int i = 0;
	int j = 0;
	ChainonData* pr = rech;
	ChainonData* po = orig;
	while(pr->suiv != NULL){
		i++;
		pr = pr->suiv;
	}
	while(po->suiv != NULL){
		j++;
		po = po->suiv;
	}
	int st = i/j*100 // nombre de personne qui correspondent aux critère qu'on veut / nombre total par age * 100
return st;
}


int main(){
	FILE* f = NULL;
	f = fopen("petite_data.csv", "r");
	if (f == NULL){
		printf("ouverture fichier impossible\n");
		exit(1);
	}
// les données sont séparé par des points virgule donc faut faire un fgets jusqu'à tombé sur la colonne qu'on veut.
	
	char ligne[Max_Ligne];
    	int num_ligne = 0;

    	while (fgets(ligne, sizeof ligne, f)) {
        	ligne[strcspn(ligne, "\r\n")] = '\0';   // retire le saut de ligne

        	char *reste = ligne;
        	char *champ;
        	int col = 0;

        	while ((champ = strsep(&reste, ";")) != NULL) {
        	
        		// on doit récupérer le contenue des cases (&reste)
            		printf("ligne %d, col %d : %s\n", num_ligne, col, champ);
            		// Pour un nombre : double x = strtod(champ, NULL);
            		col++;
        	}
        	num_ligne++;
    	}
        
    
    int annee;
    int type;
    int genre;
    int birth;
    Age_data AgeData;
    ChainAge* CAge;
    while( f != EOF){
        // recupération des données
        annee =  ;
        type =   ;
        genre =  ;
        birth =  ;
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
    ChainonData* Fem;
    ChainonData* Hom;
    ChainonData* Non_ref;
    ChainonData* Cond;
    ChainonData* Pass;
    ChainonData* Piet;

    ChainonData* CoFe;
    ChainonData* CoHo;
    ChainonData* CoNr;
    ChainonData* PaFe;
    ChainonData* PaHo;
    ChainonData* PaNr;
    ChainonData* PiFe;
    ChainonData* PiHo;
    ChainonData* PiNr;
    do{
		do{
            printf("De quel âge souhaitez vous voir les statistiques?\n");
            scanf("%d", &val);
            ChainAge* pa = CAge
            while (pa != NULL){
                if (pa->elmt->elm.age == val){
                    StatAge = pa->elmt;
                }
                else{
                    pa = pa->suivt;
                }
            }
            if((pa->elmt->elm.age != val) && (pa->suivt == NULL)){
                printf("Nous n'avons pas de statistique pour cette age, veuillez en choisir un autre\n");
            }
            free(pa);
		}while((pa->elmt->elm.age != val) && (pa->suivt == NULL));
		// calcul toute les stat
        Fem = stat_femme(StatAge);
        float sfe = stat(Fem, StatAge);
        Hom = stat_homme(StatAge);
        float sho = stat(Hom, StatAge);
        Non_ref = stat_nr(StatAge);
        float snr = stat(Non_ref, StatAge);

        Cond = stat_conducteur(StatAge);
        float sco = stat(Cond, StatAge);
        Pass = stat_passager(StatAge);
        float spa = stat(Pass, StatAge);
        Piet = stat_pieton(StatAge);
        float spe = stat(Piet, StatAge);

		printf("souhaitez-vous voir les statistiques du type ou du genre des usagers ?\n");
		do{
			printf("Tapez 1 pour le type et 2 pour le genre\n");	
			scanf("%d", &tg);
			if ((tg != 1) && (tg != 2)){
				printf("Entrer une des valeurs demandé\n");
			}
		}while((tg != 1) && (tg != 2));
		
		if (tg == 1){ //type
			printf("Voulez vous voir les statistique de tous les types d'usagers ?\n0 : Oui    1 : Non\n");
			do{
				scanf("%d", &tout);
				if ((tout != 0) && (tout != 1)){
					printf("Entrer une des valeurs demandé\n");
				}
			}while(((tout != 0) && (tout != 1));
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
                printf("Parmis les personnes accidentés de %d ans, ", val);
				if (cpp == 1){
					printf("%f pourcents sont des conducteurs\n", sco);
				}
				else if (cpp == 2){
					printf("%f pourcents sont des passagers\n", spa);
				}
				else{
					printf("%f pourcents sont des pietons\n", spe);
				}
			}
		}
		if (tg == 2){ //genre
			printf("Voulez vous voir les statistique pour chacun des genre ?\n0 : Oui    1 : Non\n");
			do{
				scanf("%d", &toug);
				if ((toug != 0) && (toug != 1)){
					printf("Entrer une des valeurs demandé\n");
				}
			}while(((toug != 0) && (toug != 1));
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
			}
		}
		printf("souhaitez-vous voir une composition de statistiques ?\n0 : Oui    1 : Non\n");
		do{	
			scanf("%d", &comp);
			if ((comp != 0) && (comp != 1)){
				printf("Entrer une des valeurs demandé\n");
			}
		}while((comp != 1) && (comp != 0));
		printf("Dequels type d'usagers voulez-vous les statistiques ?\n");
		do{
			printf("Entrer 1 pour les conducteurs, 2 pour les passagers et 3 pour les pietons\n");
			scanf("%d", &cpp);
			if (((cpp != 1) && (cpp != 2)) && (cpp != 3)){
				printf("Entrer une des valeurs demandé\n");
			}	
		}while(((cpp != 1) && (cpp != 2)) && (cpp != 3));
		printf("Dequels genre voulez-vous les statistiques ?\n");
		do{
			printf("Entrer 1 pour les femmes, 2 pour les hommes et 3 pour ceux non-référencés\n");
			scanf("%d", &fhn);
			if (((fhn != 1) && (fhn != 2)) && (fhn != 3)){
				printf("Entrer une des valeurs demandé\n");
			}	
		}while(((fhn != 1) && (fhn != 2)) && (fhn != 3));
        printf("Parmis les personnes accidentés de %d ans :\n", val);
    
		if ((cpp == 1) && (fhn == 1)){
			CoFe = stat_conducteur(Fem);
            float sCF =  stat(CoFe, StatAge);
            printf("%f pourcents sont des femmes qui conduisaient\n", sCF);
		}
		else if ((cpp == 1) && (fhn == 2)){
			CoHo = stat_conducteur(Hom);
            float sCH = stat(CoHo, StatAge);
            printf("%f pourcents sont des hommes qui conduisaient\n", sCF) ;
		}
		else if ((cpp == 1) && (fhn == 3)){
			CoNr = stat_conducteur(Non_ref);
            float sCN = stat(CoNr, StatAge);
            printf("%f pourcents n'ont pas leurs genre référencés et conduisait\n", sCN);
		}
		else if ((cpp == 2) && (fhn == 1)){
			PaFe = stat_passager(Fem);
            float sPaF = stat(PaFe, StatAge);
            printf("%f pourcents sont des femmes qui etait passagères d'une voiture\n", sPaF);
		}
		else if ((cpp == 2) && (fhn == 2)){
			PaHo = stat_passager(Hom);
            float sPaH = stat(Paho, StatAge);
            printf("%f pourcents sont des hommes qui etait passages d'une voiture\n", sPaH);
		}
		else if ((cpp == 2) && (fhn == 3)){
			PaNr = stat_passager(Non_ref);
            float sPaN = stat(PaNr, StatAge);
            printf("%f pourcents n'ont pas leurs genre référencés et etait passages d'une voiture\n", sPaN);
		}
		else if ((cpp == 3) && (fhn == 1)){
			PiFe = stat_pieton(Fem);
            float sPiF = stat(PiFe, StatAge);
            printf("%f pourcents sont des femmes qui etait pietonnes\n", sPiF);
		}
		else if ((cpp == 3) && (fhn == 2)){
			PiHo = stat_pieton(Hom);
            float sPiH = stat(PiHo, StatAge);
            printf("%f pourcents sont des hommes qui etait pietons\n", sPiH);
		}
		else if ((cpp == 3) && (fhn == 3)){
			PiNr = stat_pieton(Non_ref);
            float sPiN = stat(PiNr, StatAge);
            printf("%f pourcents n'ont pas leurs genre référencés et etait pietons\n", sPiN);
            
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
