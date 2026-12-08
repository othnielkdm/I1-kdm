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

int compte(char g[], int ligne, int col, int dl, int dc, char s) {
    int n = 0;
    ligne += dl;
    col += dc;
    while (ligne >= 0 && ligne < 6 && col >= 0 && col < 7
           && g[ligne * 7 + col] == s) {
        n++;
        ligne += dl;
        col += dc;
    }
    return n;
}

int victoire(char g[], int ligne, int col) {
    char s = g[ligne * 7 + col];
    int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int i, total;

    for (i = 0; i < 4; i++) {
        total = 1
              + compte(g, ligne, col, dirs[i][0], dirs[i][1], s)
              + compte(g, ligne, col, -dirs[i][0], -dirs[i][1], s);
        if (total >= 4) {
            return 1;
        }
    }
    return 0;
}

int main() {
    char grille[42];
    tjoueur joueurs[2] = {{"Joueur 1", 'X', 0}, {"Joueur 2", 'O', 0}};
    int tour = 0, courant = 0, fini = 0;
    int col, ligne;

    printf("Grille puissance 4\n");
    initialiseGrille(grille);

    while (!fini && tour < 42) {
        afficheGrille(grille);
        col = saisieColonne(grille, joueurs[courant]);
        ligne = posePion(grille, col, joueurs[courant].symbole);
        printf("-> Pion pose ligne %i, colonne %i\n", ligne + 1, col + 1);

        if (victoire(grille, ligne, col)) {
            fini = 1;
            joueurs[courant].victoires++;
        } else {
            tour++;
            courant = 1 - courant;
        }
    }
    afficheGrille(grille);
    if (fini) {
        printf("%s (%c) a gagne !\n", joueurs[courant].nom, joueurs[courant].symbole);
    } else {
        printf("Grille pleine : match nul.\n");
    }
    return 0;
}
