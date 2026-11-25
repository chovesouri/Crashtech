int chargercsv(const char *chemin){
    
    FILE *f = fopen(chemin, "r");
    if (f==NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir %s\n", chemin);
        return -1;
    }
