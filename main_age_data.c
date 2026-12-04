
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
    	
    	
    	
    	
    	//demander à l'utilisateur ce qu'il veut voir comme stat
    	int min = age_min;
    	int max = age_max;
    	int fin == 1;
   	int val; // choix age
    	int tg; // type ou genre
    	int tout;
    	int cpp; // conducteur passager ou pieton
    	int toug;
    	int fhn; // femme homme ou non-ref
    	int comp;
    	do{
		printf("De quel âge souhaitez vous voir les statistiques?\n");
		do{
			printf("Entrer un age entre %d et %d ans inclus\n", min, max);
			scanf("%d", &val);
			if((val >= max) && (val <= min)){
				printf("choisissez un age entre %d et %d\n", min, max);
			}
		}while((val <= max) && (val >= min));
		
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
				// afficher tout les types (lignes de cases)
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
				if (cpp == 1){
					// affiche les stat des conducteurs (case)
				}
				else if (cpp == 2){
					// affiche les stat des passagers (case)
				}
				else{
					//afficher les stat des pietons (case)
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
				// afficher tout les genre (lignes de cases)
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
				if (fhn == 1){
					// affiche les stat des femmes (case)
				}
				else if (fhn == 2){
					// affiche les stat des hommes (case)
				}
				else{
					//afficher les stat des non-ref (case)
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
				if ((cpp == 1) && (fhn == 1)){
					// afficher conducteur femme 
				}
				else if ((cpp == 1) && (fhn == 2)){
					// afficher conducteur homme
				}
				else if ((cpp == 1) && (fhn == 3)){
					// afficher conducteur nr
				}
				else if ((cpp == 2) && (fhn == 1)){
					// afficher passager femme
				}
				else if ((cpp == 2) && (fhn == 2)){
					// afficher passager homme
				}
				else if ((cpp == 2) && (fhn == 3)){
					// afficher passager nr
				}
				else if ((cpp == 3) && (fhn == 1)){
					// afficher pieton femme
				}
				else if ((cpp == 3) && (fhn == 2)){
					// afficher pieton homme
				}
				else if ((cpp == 3) && (fhn == 3)){
					// afficher pieton nr
				}
	
	
	
	
	}while(fin != 1);
	fclose(f);
return 0;
}
