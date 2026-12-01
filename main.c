#include <stdio.h>

typedef struct joueur {
    char nom[50];
    char symbole;
    int victoires;
} tjoueur;

void initialiseGrille(char g[]) {
    int i;
    for (i = 0; i < 42; i++) {
        g[i] = ' ';
    }
}

void afficheGrille(char g[]) {
    int l, c;
    printf("\n");
    for (c = 0; c < 7; c++) {
        printf("  %i ", c + 1);
    }
    printf("\n");
    for (l = 0; l < 6; l++) {
        for (c = 0; c < 7; c++) printf("+---");
        printf("+\n");
        for (c = 0; c < 7; c++) {
            printf("| %c ", g[l * 7 + c]);
        }
        printf("|\n");
    }
    for (c = 0; c < 7; c++) printf("+---");
    printf("+\n\n");
}

int convertitColonne(char mot[]) {
    if (mot[1] != '\0') {
        return -1;
    }
    if (mot[0] >= '1' && mot[0] <= '7') {
        return mot[0] - '1';
    }
    return -1;
}

int saisieColonne(char g[], tjoueur j) {
    char mot[100];
    int col, ok;
    do {
        ok = 0;
        printf("%s (%c), choisissez une colonne (1 a 7) : ", j.nom, j.symbole);
        scanf("%99s", mot);
        col = convertitColonne(mot);
        if (col == -1) {
            printf("Erreur : tapez un seul chiffre compris entre 1 et 7.\n");
        } else {
            if (g[col] != ' ') {
                printf("Erreur : la colonne %i est pleine.\n", col + 1);
            } else {
                ok = 1;
            }
        }
    } while (ok == 0);
    return col;
}

int posePion(char g[], int col, char symbole) {
    int ligne;
    ligne = 5;
    while (g[ligne * 7 + col] != ' ') {
        ligne--;
    }
    g[ligne * 7 + col] = symbole;
    return ligne;
}

int main() {
    char grille[42];
    tjoueur testeur = {"Testeur", 'X', 0};
    int tour, col, ligne;

    printf("=== TEST ETAPE 2 : Saisie et gravite (8 coups) ===\n");
    initialiseGrille(grille);

    for (tour = 0; tour < 8; tour++) {
        afficheGrille(grille);
        col = saisieColonne(grille, testeur);
        ligne = posePion(grille, col, testeur.symbole);
        printf("-> Pion pose ligne %i, colonne %i\n", ligne + 1, col + 1);
    }
    afficheGrille(grille);

    return 0;
}
