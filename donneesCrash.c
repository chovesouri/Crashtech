#include <stdio.h>
#include <stdlib.h>

typedef struct victime {
    unsigned char age, type, gravite, genre;
    struct victime *suivant;
} Victime;

typedef struct vehicule {
    int id;
    signed char trajet;         
    Victime *victimes;
    struct vehicule *suivant;
} Vehicule;

typedef struct arbre {
    long long cle;               
    Vehicule *vehicules;
    struct arbre *fg;
    struct arbre *fd;
    signed char equilibre;
} Arbre;

long long Creationdelacle(int annee, int collision_id) {
    return (long long)annee * 1000000000LL + collision_id;
}

Vehicule *trouverOuAjouterVehicule(Arbre *noeud, int id, int trajet){
    if (noeud == NULL) {
        return NULL;
    }
  Vehicule *courant=noeud->vehicules;
    while(courant != NULL){
  
    if(courant->id == id){
        return courant;
    }
    courant = courant->suivant;
    }

    Vehicule *nouveau = (Vehicule *)malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        printf("Erreur d'allocation mémoire pour le véhicule");
        exit(1);
    }
   
    nouveau->id = id;
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;

   
    nouveau->suivant = noeud->vehicules;
    noeud->vehicules = nouveau;

    return nouveau;

}
void ajouterVictime(Vehicule *v, const Ligne *l) {
    if (v == NULL || l == NULL) {
        return;
    }
    Victime *nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        fprintf(stderr, "Erreur : alloc memoire victime");
        exit(EXIT_FAILURE);
    }

   
    int ageReel = l->annee - l->annee_naissance;
    if (ageReel < 0 || ageReel > 130) {
        nouvelle->age = 255;
    } else {
        nouvelle->age = ageReel;
    }

    nouvelle->type = l->utilisateur_type;
    nouvelle->genre = l->genre;
    nouvelle->gravite = l->severite;
    nouvelle->suivant = v->victimes;
    v->victimes = nouvelle;
}


Arbre* creerArbre(long long cle) {
    Arbre* noeud = malloc(sizeof(Arbre));

    if (noeud == NULL) {
        exit(EXIT_FAILURE);
    }

    noeud->cle = cle;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;
    noeud->vehicules = NULL;
    
    

    return noeud;
}


int max2(int a, int b) {
    return (a > b) ? a : b;
}


int min2(int a, int b) {
    return (a < b) ? a : b;
}


int max3(int a, int b, int c) {
    return max2(max2(a, b), c);
}


int min3(int a, int b, int c) {
    return min2(min2(a, b), c);
}


Arbre* rotationDroite(Arbre* a) {
    Arbre* pivot = a->fg;
    int eq_a, eq_p;

    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min2(eq_p, 0) + 1;
    pivot->equilibre = max3(
        eq_a + 2,
        eq_a + eq_p + 2,
        eq_p + 1
    );

    return pivot;
}


Arbre* rotationGauche(Arbre* a) {
    Arbre* pivot = a->fd;
    int eq_a, eq_p;

    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max2(eq_p, 0) - 1;
    pivot->equilibre = min3(
        eq_a - 2,
        eq_a + eq_p - 2,
        eq_p - 1
    );

    return pivot;
}


Arbre* doubleRotationGauche(Arbre* a) {
    a->fd = rotationDroite(a->fd);

    return rotationGauche(a);
}


Arbre* doubleRotationDroite(Arbre* a) {
    a->fg = rotationGauche(a->fg);

    return rotationDroite(a);
}


Arbre* equilibrageAVL(Arbre* a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }
        else {
            return doubleRotationGauche(a);
        }
    }
    else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }
        else {
            return doubleRotationDroite(a);
        }
    }

    return a;
}


Arbre* insertionAVL(Arbre* a, long long e, int* h) {
    if (a == NULL) {
        *h = 1;

        return creerArbre(e);
    }
    else if (e < a->cle) {
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;
    }
    else if (e > a->cle) {
        a->fd = insertionAVL(a->fd, e, h);
    }
    else {
        *h = 0;

        return a;
    }

    if (*h != 0) {
        a->equilibre += *h;
        a = equilibrageAVL(a);

        if (a->equilibre == 0) {
            *h = 0;
        }
        else {
            *h = 1;
        }
    }

    return a;
}


void libererArbre(Arbre* a) {
    if (a != NULL) {
        libererArbre(a->fg);
        libererArbre(a->fd);

        free(a);
    }
}


Arbre* recherche(Arbre* a, long long e) {
    if (a == NULL) {
        return NULL;
    }
    else if (a->cle == e) {
        return a;
    }
    else if (e < a->cle) {
        return recherche(a->fg, e);
    }
    else {
        return recherche(a->fd, e);
    }
}


Arbre* creationarbre(char* chemin) {
    int annee, collision_id;
    int c, d, e, f, g, h, i;
    int hauteur = 0;

    FILE* fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        return NULL;
    }

    char ligne[256];

    // Sauter les deux premières lignes
    if (fgets(ligne, sizeof(ligne), fichier) == NULL ||
        fgets(ligne, sizeof(ligne), fichier) == NULL) {

        fclose(fichier);

        return NULL;
    }

    Arbre* racine = NULL;

    while (fscanf(
        fichier,
        "%d;%d;%d;%d;%d;%d;%d;%d;%d",
        &annee, &collision_id, &c,
        &d, &e, &f, &g, &h, &i
    ) == 9) {

        long long cle = Creationdelacle(annee, collision_id);

        racine = insertionAVL(racine, cle, &hauteur);
    }

    fclose(fichier);

    return racine;
}


int main(void) {
    Arbre* racine = creationarbre("petite_data");

    if (racine == NULL) {
        printf("Impossible de charger le fichier ou arbre vide.\n");

        return 1;
    }

    int annee, collision_id;

    printf("Donne ton annee : ");
    scanf("%d", &annee);

    printf("Donne ton id : ");
    scanf("%d", &collision_id);

    long long cle = Creationdelacle(annee, collision_id);

    Arbre* resultat = recherche(racine, cle);

    if (resultat != NULL) {
        printf("Collision trouvee !\n");
    }
    else {
        printf("Collision non trouvee.\n");
    }

    libererArbre(racine);

    return 0;
}
