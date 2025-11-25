#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Livre {
    int id;
    char titre[50];
    int annee;
    struct Livre *suivant;
} Livre;

typedef struct Liste {
    Livre *premier;
    int nb_livres;
} Liste;

//  Créer une liste vide de livre
Liste* creer_liste() {
    Liste * liste = (Liste*)malloc(sizeof(Liste));
    liste -> premier = NULL;
    liste -> nb_livres = 0;
    return liste;
}

//  Insérer un livre en tête de liste
void inserer_tete(Liste *liste, int id, char titre[], int annee) {
    Livre * nouveau = (Livre*)malloc(sizeof(Livre));
    nouveau -> id = id;
    strcpy(nouveau -> titre, titre);
    nouveau -> annee = annee;
    nouveau -> suivant = liste->premier;
    liste -> premier = nouveau;
    liste -> nb_livres++;
}


// Insérer un livre en fin de liste
void inserer_fin(Liste *liste, int id, char titre[], int annee) {
    Livre * nouveau = (Livre*)malloc(sizeof(Livre));
    nouveau -> id = id;
    strcpy(nouveau->titre, titre);
    nouveau -> annee = annee;
    nouveau -> suivant = NULL;
    
    if (liste->premier == NULL) {
        liste->premier = nouveau;
    } else {
        Livre * courant = liste->premier;
        while (courant -> suivant != NULL) {
            courant = courant->suivant;
        }
        courant->suivant = nouveau;
    }
    liste->nb_livres++;
}

//  Rechercher un livre par identifiant
Livre * rechercher_livre(Liste * liste, int id) {
    Livre *courant = liste->premier;
    while (courant != NULL) {
        if (courant->id == id) {
            return courant;
        }
        courant = courant -> suivant;
    }
    return NULL;
}

//  Supprimer un livre par identifiant
void supprimer_livre(Liste * liste, int id) {
    if (liste -> premier == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    
    Livre * courant = liste->premier;
    Livre * precedent = NULL;
}


// Afficher tous les livres
void afficher_livres(Liste *liste) {
    if (liste->premier == NULL) {
        printf("La bibliotheque est vide.\n");
        return;
    }
    
    printf("\n LISTE DES LIVRES (%d livres) \n", liste->nb_livres);
    Livre *courant = liste->premier;
    while (courant != NULL) {
        printf("ID: %d | Titre: %s | Année: %d\n", 
               courant->id, courant->titre, courant->annee);
        courant = courant->suivant;
    }
    printf(" FIN DE LA LISTE \n\n");
}


//  Programme principal de test
int main() {
    // Création de la liste
    Liste * bibliotheque = creer_liste();
    
    printf(" GESTION DE BIBLIOTHEQUE \n");
    
    // Insertion de livres
    inserer_tete(bibliotheque, 1, "Mariama Ba", 2000);
    inserer_fin(bibliotheque, 2, "Une Vie de Boy", 2001);
    inserer_tete(bibliotheque, 3, "La Colegienne ", 2003);
    inserer_fin(bibliotheque, 4, "Pere Riche ", 1999);
    
    // Affichage initial
    afficher_livres(bibliotheque);
    
    // Recherche d'un livre
    printf(" RECHERCHE \n");
    Livre * livre_trouve = rechercher_livre(bibliotheque, 2);
    if (livre_trouve != NULL) {
        printf("Livre trouve: %s (%d)\n", livre_trouve->titre, livre_trouve->annee);
    } else {
        printf("Livre non trouve.\n");
    }
    
    
    // Suppression d'un livre
    printf(" SUPPRESSION \n");
    supprimer_livre(bibliotheque, 1);
    afficher_livres(bibliotheque);
    
    
   
}
