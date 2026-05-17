#ifndef PILE_H
#define PILE_H

#include "carte.h"


// Alloue et initialise une seule carte
carte* creer_carte(int valeur, const char* couleur);

// Cree le paquet complet de 52 cartes
carte* initialiser_paquet();

// Melange les cartes de façon aleatoire
carte* melanger_paquet(carte* tete);

// Libere la memoire occupee par les cartes
void liberer_paquet(carte* tete);

#endif