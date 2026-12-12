#include <stdio.h>
#include <stdlib.h>
#include "Lecture.h"
#include "donneesCrash.h"

/* creation d'une cle */ 
long long Creationdelacle(int annee, int collision_id) {
    return (long long)annee * 1000000000 + collision_id;
}

/* cherche vehicule, le renvoie s'il existe, le crée s'il n'existe pas*/
Vehicule *trouverOuAjouterVehicule(Arbre *noeud, int id, int trajet){
    if (noeud == NULL) {
        return NULL;
    }
  Vehicule *courant=noeud->vehicules;
    while(courant != NULL){
  
        if(courant->id == id){
        /* fichier melange : si le trajet n'etait pas renseigne, on prend celui de cette ligne */
        if (courant->trajet == 0 && trajet >= 1) {
            courant->trajet = trajet;

              if (courant->trajet > 6) {
               courant->trajet = 6;
            }
        }
        return courant;
    }
    courant = courant->suivant;
    }

    Vehicule *nouveau = (Vehicule *)malloc(sizeof(Vehicule));
    if (nouveau == NULL) {
        fprintf(stderr,"Erreur d'allocation mémoire pour le véhicule");
        exit(EXIT_FAILURE);
    }
   
    nouveau->id = id;
     if (trajet < 1) {
    nouveau->trajet = 0;
    } else if (trajet > 6) {
    nouveau->trajet = 6;
    } else {
    nouveau->trajet = trajet;
    }
    nouveau->victimes = NULL;

   
    nouveau->suivant = noeud->vehicules;
    noeud->vehicules = nouveau;

    return nouveau;

}

/*ajoute victime a la liste des victimes d'un vehicule*/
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
    if (a > b)
    {
       return a;
    }
    else
    {
        return b;
    }
}


int min2(int a, int b) {
       if (a < b)
    {
       return a;
    }
    else
    {
       return b;
    }
  }


int max3(int a, int b, int c) {
   int max = max2(a, b);

    if (c > max)
    {
        return c;
    }
    else
    {
       return max;
    }
}


int min3(int a, int b, int c) {
    int min = min2(a, b);

    if (c < min)
    {
        return c;
    }
    else
    {
       return min;
    }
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
        Vehicule *v = a->vehicules;
while (v != NULL) {
    Victime *p=v->victimes;
  while (p != NULL) {
        Victime *suivant = p->suivant; // garder le suivant avant free
        free(p);
        p = suivant;
    }
    Vehicule *suivant = v->suivant; // garder le suivant avant free
    free(v);
    v = suivant;
}
        free(a);
    }
}

/*recherche un accident*/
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

/*lecture du fichier, creation de l'AVL*/
Arbre *chargerDonneesCrash(const char *nomFichier) {
    char texte[256];
    Ligne l;
    int hauteur = 0;
    int numeroLigne = 1;
    Arbre *racine = NULL;

    FILE *fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", nomFichier);
        exit(EXIT_FAILURE);
    }

    if (fgets(texte, sizeof texte, fichier) == NULL) {
        fprintf(stderr, "Erreur : fichier vide\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }
   while (fgets(texte, sizeof texte, fichier) != NULL) {
        numeroLigne++;
   if (analyserLigne(texte, &l) == 0 || l.annee < 2005 || l.annee > 2024) {
            fprintf(stderr, "Erreur : ligne %d invalide ", numeroLigne);
            fclose(fichier);
           libererArbre(racine);
            exit(EXIT_FAILURE);
        }
   long long cle = Creationdelacle(l.annee, l.collision_id);
   racine = insertionAVL(racine, cle, &hauteur);
   Arbre *noeud = recherche(racine, cle);
   Vehicule *v = trouverOuAjouterVehicule(noeud, l.vehicule_id, l.but);
        ajouterVictime(v, &l);
    }
  fclose(fichier);
  return racine;
}
/*  motif du trajet (0 a 6) */
static const char *texteTrajet(int trajet) {
    static const char *textes[] = {"non renseigne", "domicile-travail",
        "domicile-ecole", "courses", "deplacement professionnel",
        "loisirs", "autre"};
    return textes[trajet];
}

/*  genre de la victime */
static const char *texteGenre(int genre) {
    if (genre == 1) {
        return "homme";
    }
    if (genre == 2) {
        return "femme";
    }
    return "non releve";
}

/*  type d'usager */
static const char *texteType(int type) {
    switch (type) {
        case 1: return "conducteur";
        case 2: return "passager";
        case 3: return "pieton";
        default: return "autre";
    }
}

/*  gravite des blessures */
static const char *texteGravite(int gravite) {
    switch (gravite) {
        case 1: return "indemne";
        case 2: return "tue";
        case 3: return "blesse grave";
        case 4: return "blesse leger";
        default: return "inconnue";
    }
}

/* recapitulatif d'un accident, ses vehicules puis leurs victimes */
void afficherAccident(const Arbre *noeud) {
    if (noeud == NULL) {
        return;
    }

    printf("\n===== Accident %lld / %lld =====\n",
           noeud->cle / 1000000000, noeud->cle % 1000000000);

    const Vehicule *v = noeud->vehicules;
    while (v != NULL) {
        printf("\nVehicule %d - trajet : %s\n", v->id, texteTrajet(v->trajet));
        const Victime *p = v->victimes;
        while (p != NULL) {
            if (p->age == 255) {
                printf("  - age inconnu");
            } else {
                printf("  - %d ans", p->age);
            }
            printf(", %s, %s, %s\n", texteGenre(p->genre), texteType(p->type), texteGravite(p->gravite));
            p = p->suivant;
        }
        v = v->suivant;
    }
}
