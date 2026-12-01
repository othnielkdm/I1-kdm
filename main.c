#include <stdio.h>

void affichage_menu(void)
{
    printf("\n-------------------MENU-------------------\n");
    printf("choisissez le numero de la colonne ( entre 1 et 7 ) pour rentrer votre jeton dans la colonne\n");
}

void remplir_grille(char grille[6][7]) {
    int i, j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 7; j++) {
            grille[i][j] = '.';
        }
    }
}

void affiche_grille(char grille[6][7]) {
    int i, j;
    printf("\n");
    for (i = 0; i < 6; i++) {
        printf("|");
        for (j = 0; j < 7; j++) {
            printf(" %c |", grille[i][j]);
        }
        printf("\n");
    }
    printf("  1   2   3   4   5   6   7\n");
}

int mettre_piece(char grille[6][7], int j, int com) {
    int i;
    for (i = 5; i >= 0; i--) {
        if (grille[i][j] == '.') {
            if (com % 2 == 0) {
                grille[i][j] = 'X';
            }
            else {
                grille[i][j] = 'O';
            }
            return 1;
        }
    }
    return -1;
}

int main(void) {
    char grille[6][7];
    int choix, com = 0;
    remplir_grille(grille);
    affiche_grille(grille);

    do {
        do {
            if (com % 2 == 0) {
                printf("Joueur 1, joue\n");
            }
            else {
                printf("Joueur 2, joue\n");
            }
            affichage_menu();
            scanf("%d", &choix);
            for (int x = 0; x < 25; x++) {
                printf("\n");
            }
        } while ((choix < 1 || choix > 7) && choix != 0);

        if (choix != 0) {
            if (mettre_piece(grille, choix - 1, com) == -1) {
                printf("Cette colonne est pleine\n");
            } else {
                com++;
            }
            affiche_grille(grille);
        }
    } while (choix != 0);

    return 0;
}

