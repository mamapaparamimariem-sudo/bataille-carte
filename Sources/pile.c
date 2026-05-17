#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../Headers/carte.h" // Pour les structures carte et Joueur
#include "../Headers/jeu.h"
#include "../Headers/pile.h"
#include "../Headers/file.h"

// Fonction pour créer une nouvelle carte proprement
carte* creer_carte(int valeur, const char* couleur) {
    carte* nouvelle = (carte*)malloc(sizeof(carte));
    if (nouvelle == NULL) return NULL;
    
    nouvelle->valeur = valeur;
    // On copie le texte de la couleur
    snprintf(nouvelle->couleur, sizeof(nouvelle->couleur), "%s", couleur);
    nouvelle->suivant = NULL;
    
    return nouvelle;
}

// Fonction pour initialiser le paquet complet de 52 cartes
carte* initialiser_paquet() {
    carte* tete = NULL;
    const char* couleurs[] = {"Coeur", "Carreau", "Trefle", "Pique"};
    
    // Pour chaque couleur (4)
    for (int i = 0; i < 4; i++) {
        // Pour chaque valeur (de 2 à 14, où 14 est l'As)
        for (int v = 2; v <= 14; v++) {
            carte* nouvelle = creer_carte(v, couleurs[i]);
            // On empile (LIFO)
            nouvelle->suivant = tete;
            tete = nouvelle;
        }
    }
    return tete;
}

// Fonction pour mélanger le paquet
// Comme c'est une liste chainée, le plus simple est de transformer 
// la liste en tableau, mélanger le tableau, puis reconstruire la liste.
carte* melanger_paquet(carte* tete) {
    if (tete == NULL) return NULL;

    // 1. Compter les cartes
    int n = 0;
    carte* temp = tete;
    while (temp) { n++; temp = temp->suivant; }

    // 2. Mettre dans un tableau de pointeurs
    carte** tableau = malloc(n * sizeof(carte*));
    temp = tete;
    for (int i = 0; i < n; i++) {
        tableau[i] = temp;
        temp = temp->suivant;
    }

    // 3. Melanger le tableau (Algorithme de Fisher-Yates)
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        carte* aide = tableau[i];
        tableau[i] = tableau[j];
        tableau[j] = aide;
    }

    // 4. Reconstruire la liste chainée
    for (int i = 0; i < n - 1; i++) {
        tableau[i]->suivant = tableau[i+1];
    }
    tableau[n-1]->suivant = NULL;
    
    carte* nouvelle_tete = tableau[0];
    free(tableau);
    return nouvelle_tete;
}

// Fonction pour libérer toute une pile/liste de cartes
void liberer_paquet(carte* tete) {
    while (tete != NULL) {
        carte* temp = tete;
        tete = tete->suivant;
        free(temp);
    }
}