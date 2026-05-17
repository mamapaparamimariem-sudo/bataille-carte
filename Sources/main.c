#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Headers/carte.h"
#include "../Headers/jeu.h"
#include "../Headers/file.h"
#include "../Headers/pile.h"
#include <time.h>

int main() {
    int choix;

    do {
        printf("\n==================================\n");
        printf("    BIENVENUE AU JEU DE BATAILLE   \n");
        printf("==================================\n");
        printf(" 1. Commencer le jeu\n");
        printf(" 2. Afficher les regles\n");
        printf(" 3. Quitter\n");
        printf("----------------------------------\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("\n--- Preparation de la Bataille ---\n");
                carte *monPaquet = initialiser_paquet();
                monPaquet = melanger_paquet(monPaquet);

                Joueur p1, p2;

                printf("Entrez votre nom : ");
                scanf("%s", p1.nom); 
                p1.paquet = NULL;

                strcpy(p2.nom, "Ordinateur");
                p2.paquet = NULL;

                

                // On distribue
                distribuer(monPaquet, &p1, &p2);
                printf("Cartes distribuees ! 26 pour chaque joueur.\n");


                while (getchar() != '\n'); // Vide le tampon pour que le jeu attende vraiment ton Entrée
                jouer_partie(&p1, &p2);


                // UNE FOIS QUE LA PARTIE EST FINIE :
                liberer_paquet(p1.paquet); // On vide la main du Joueur 1
                liberer_paquet(p2.paquet); // On vide la main de l'Ordinateur
                printf("\nPartie terminee, memoire nettoye.\n");
                break;

            case 2:
                printf("\n--- REGLES DU JEU ---\n");
                printf("La carte la plus forte l'emporte !\n");
                break;

            case 3:
                printf("Au revoir !\n");
                break;

            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 3);

    return 0; 
}