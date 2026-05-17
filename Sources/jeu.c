#include <stdlib.h>
#include <string.h>
#include "../Headers/carte.h"
#include "../Headers/file.h"
#include "../Headers/liste.h"
#include "../Headers/pile.h"
#include <time.h>
#include <stdio.h>


void jouer_partie(Joueur *j1, Joueur *j2) {
    int tour = 1; // <--- IL DOIT ETRE ICI (AVANT LE WHILE)

    while (j1->paquet != NULL && j2->paquet != NULL) {
        printf("\n[TOUR %d] - Appuyez sur ENTREE", tour);
        while (getchar() != '\n'); 

        carte *c1 = j1->paquet;
        carte *c2 = j2->paquet;
        
        // On retire les cartes des mains
        j1->paquet = j1->paquet->suivant;
        j2->paquet = j2->paquet->suivant;

        printf("%s : %d de %s\n", j1->nom, c1->valeur, c1->couleur);
        printf("%s : %d de %s\n", j2->nom, c2->valeur, c2->couleur);

        if (c1->valeur > c2->valeur) {
            printf(">> %s remporte le pli !\n", j1->nom);
            ajouter_en_queue(j1, c1);
            ajouter_en_queue(j1, c2);
        } 
        else if (c2->valeur > c1->valeur) {
            printf(">> %s remporte le pli !\n", j2->nom);
            ajouter_en_queue(j2, c2);
            ajouter_en_queue(j2, c1);
        } 
        else {
            printf(">> BATAILLE ! Accumulation des cartes...\n");
            
            // On crée un pot commun avec les deux cartes actuelles
            carte *pot = c1;
            c1->suivant = c2;
            c2->suivant = NULL;

            int bataille_finie = 0;
            while (!bataille_finie) {
                // 1. Vérifier si les joueurs ont assez de cartes (il en faut au moins 2)
                if (j1->paquet == NULL || j1->paquet->suivant == NULL || 
                    j2->paquet == NULL || j2->paquet->suivant == NULL) {
                    printf("Un joueur n'a plus assez de cartes pour la bataille !\n");
                    // On rend tout au hasard ou on arrête
                    bataille_finie = 1;
                    break; 
                }

                // 2. Poser une carte CACHÉE de chaque côté
                carte *cachee1 = j1->paquet;
                j1->paquet = j1->paquet->suivant;
                carte *cachee2 = j2->paquet;
                j2->paquet = j2->paquet->suivant;
                
                // 3. Poser une nouvelle carte VISIBLE
                carte *v1 = j1->paquet;
                j1->paquet = j1->paquet->suivant;
                carte *v2 = j2->paquet;
                j2->paquet = j2->paquet->suivant;

                printf("Cartes cachees posees...\n");
                printf("%s : %d de %s\n", j1->nom, v1->valeur, v1->couleur);
                printf("%s : %d de %s\n", j2->nom, v2->valeur, v2->couleur);

                // Ajouter tout ce beau monde au pot (v1, v2, cachee1, cachee2)
                v1->suivant = v2;
                v2->suivant = cachee1;
                cachee1->suivant = cachee2;
                cachee2->suivant = pot;
                pot = v1; // Le pot pointe maintenant sur le haut de cette pile

                if (v1->valeur > v2->valeur) {
                    printf(">> %s gagne la bataille et rafle tout !\n", j1->nom);
                    // On donne TOUT le pot au gagnant
                    while (pot != NULL) {
                        carte *suiv = pot->suivant;
                        ajouter_en_queue(j1, pot);
                        pot = suiv;
                    }
                    bataille_finie = 1;
                } 
                else if (v2->valeur > v1->valeur) {
                    printf(">> %s gagne la bataille et rafle tout !\n", j2->nom);
                    while (pot != NULL) {
                        carte *suiv = pot->suivant;
                        ajouter_en_queue(j2, pot);
                        pot = suiv;
                    }
                    bataille_finie = 1;
                }
                else {
                    printf(">> ENCORE UNE EGALITE ! On continue la bataille !\n");
                    // On reste dans le while et on rajoute des cartes au pot
                }
            }
        }
        
        tour++; //incrementation
    }

    // Annonce du vainqueur final après la boucle
    printf("\n==============================\n");
    if (j1->paquet == NULL) {
        printf("Victoire finale de %s ! Bravo !\n", j2->nom);
    } else {
        printf("Victoire finale de %s ! Bravo !\n", j1->nom);
    }
    printf("==============================\n");
}