#include <stdio.h>
#include <stdlib.h>
#include "../Headers/carte.h"
#include "../Headers/jeu.h"
#include "../Headers/file.h"
#include "../Headers/pile.h"

// Ajoute une carte à la fin du paquet du joueur (File)
void ajouter_en_queue(Joueur *j, carte *nouvelle) {
    if (nouvelle == NULL) return;
    
    // La carte ajoutée devient la dernière, donc elle ne pointe sur rien
    nouvelle->suivant = NULL; 

    if (j->paquet == NULL) {
        // Si le joueur n'avait plus de cartes, sa main commence ici
        j->paquet = nouvelle;
    } else {
        // Sinon, on l'accroche après l'actuelle dernière carte
        j->dernier->suivant = nouvelle;
    }
    
    // On met à jour le pointeur "dernier" pour qu'il pointe sur la nouvelle carte
    j->dernier = nouvelle;
}

// Distribue les 52 cartes du paquet principal aux deux joueurs
void distribuer(carte *paquet, Joueur *j1, Joueur *j2) {
    carte *courant = paquet;
    int i = 0;

    while (courant != NULL) {
        carte *suiv = courant->suivant; // On sauvegarde la suite avant de couper le lien
        
        if (i % 2 == 0) {
            ajouter_en_queue(j1, courant);
        } else {
            ajouter_en_queue(j2, courant);
        }
        
        courant = suiv;
        i++;
    }
    printf("Cartes distribuees ! 26 pour chaque joueur.\n");
}