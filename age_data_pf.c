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

Age_data initialisation(Age_data* a; int naissance, int mort, int type, int genre){
	a->age = mort-naissance;
	a->type = type;
	a->genre = genre;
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

ChainAge* ajout_Fin(ChainAge* f, ChainonData* c){// une chaine par age
	if (f == NULL){
		if(c == NULL){
			exit(1);
		}
		else{
			return c;
		}
	}
	ChainAge* p = f;
	while (p->suivt != NULL){
		if (p->elmt->elm->age == c->elm->age){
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

ChainonData* stat_nb(ChainonData* a){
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
	
int age_min(ChainAge* a){
	if(a==NULL){
		exit(1);
	}
	int min = 0;
	ChainAge* p;
	while(p != NULL){
		if (p->elmt->elm->age < min){
			min = p->elmt->elm->age;
		}
		p = p->suivt;
	}
return min;}

int age_max(ChainAge* a){
	if(a==NULL){
		exit(1);
	}
	int max = 0;
	ChainAge* p;
	while(p != NULL){
		if (p->elmt->elm->age > max){
			max = p->elmt->elm->age;
		}
		p = p->suivt;
	}
return max;}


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
    	// afficher un graphe
    	
    	
    	int min = age_min;
    	int max = age_max;
    	//demander à l'utilisateur ce qu'il veut voir comme stat
    	printf("Souhaitez-vous voir des précisions sur les statistique d'un age en particulier\n 1:oui     0:non\n");
    	int a;
    	do{
    		scanf("%d", &a);
    		if(a!= 0 || a!=1){
    			printf(" veillez entrer l'une des valeurs proposées\n");
    		}
    	}while (a!= 0 || a!=1);
    	if (a == 0){
    		return 0;
    	}
    	else{
    		int fin;
    		do{
			printf("De quel âge souhaitez vous voir les statistiques?\n Entre %d et %d ans inclus\n");
	
	printf("1 : proportion de femmes de dans les accidents\n");
	printef("
	
	
		}while(fin != 1);
	fclose(f);
return 0;
}
