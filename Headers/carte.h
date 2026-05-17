#ifndef CARTE_H
#define CARTE_H

typedef struct carte
{
    int valeur; // de 2 à 14 (11=Valet, 12=Dame, 13=Roi, 14=As)
    char couleur[10]; // "Coeur", "Pique", "Carreau", "Trefle"
    struct carte *suivant; // L'adresse de la carte suivante

} carte;


typedef struct Joueur {
    char nom[20];
    carte *paquet; // Le pointeur vers la première carte de la main
    carte *dernier;
} Joueur;

#endif