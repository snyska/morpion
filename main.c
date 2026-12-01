#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * affiche la grille de morpion
 * @param tab
 */
void affichage(char tab[3][3]) {
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", tab[i][0], tab[i][1], tab[i][2]);
        if (i < 2) {
            printf("---+---+---\n");
        }
    }
}


/**
 * joue le coup que le joueur souhaite jouer si il est disponible
 * @param tab
 * @param joueur
 * @return true
 */
bool placement_joueur(char tab[3][3], char joueur) {
    int x, y;
    while (true) {
        printf("Choisir les coordonnees x,y (entre 1 et 3) : ");
        scanf("%i %i", &x, &y);
        if (x >= 1 && x <= 3 && y >= 1 && y <= 3 && tab[x - 1][y - 1] == ' ') {
            tab[x - 1][y - 1] = joueur;
            return true;
        } else {
            printf("Coordonnees invalides.\n");
        }
    }
}


/**
 * un bot qui joue aléatoirement
 * @param tab
 * @param joueur
 * @return true
 */
bool bot(char tab[3][3],char joueur) {
    while (true) {
        int x = rand() % 3 + 1;
        int y = rand() % 3 + 1;
        if (x >= 1 && x <= 3 && y >= 1 && y <= 3 && tab[x - 1][y - 1] == ' ') {
            tab[x - 1][y - 1] = joueur;
            printf("le bot a jouer %i,%i\n", x, y);
            return true;
        }
    }
}


/**
 *Condition de victoir des deux joueur
 *@param tab
 *@param joueur
 *@return true
 */
bool resultat(char tab[3][3],char joueur[2]) {
    /*Condition pour que le Joueur 1 gagne */
    if ((tab[0][0] == 'X' && tab[0][1] == 'X' && tab[0][2] == 'X') ||
        (tab[1][0] == 'X' && tab[1][1] == 'X' && tab[1][2] == 'X') ||
        (tab[2][0] == 'X' && tab[2][1] == 'X' && tab[2][2] == 'X') ||
        (tab[0][0] == 'X' && tab[1][0] == 'X' && tab[2][0] == 'X') ||
        (tab[0][1] == 'X' && tab[1][1] == 'X' && tab[2][1] == 'X') ||
        (tab[0][2] == 'X' && tab[1][2] == 'X' && tab[2][2] == 'X') ||
        (tab[0][0] == 'X' && tab[1][1] == 'X' && tab[2][2] == 'X') ||
        (tab[0][2] == 'X' && tab[1][1] == 'X' && tab[2][0] == 'X')) {
        printf("__________________________\n");
        printf("Le joueur %c a gagne !!\n",joueur[0]);
        return true;
    }
    /*Condition pour que le Joueur 2 gagne  */
    if ((tab[0][0] == 'O' && tab[0][1] == 'O' && tab[0][2] == 'O') ||
        (tab[1][0] == 'O' && tab[1][1] == 'O' && tab[1][2] == 'O') ||
        (tab[2][0] == 'O' && tab[2][1] == 'O' && tab[2][2] == 'O') ||
        (tab[0][0] == 'O' && tab[1][0] == 'O' && tab[2][0] == 'O') ||
        (tab[0][1] == 'O' && tab[1][1] == 'O' && tab[2][1] == 'O') ||
        (tab[0][2] == 'O' && tab[1][2] == 'O' && tab[2][2] == 'O') ||
        (tab[0][0] == 'O' && tab[1][1] == 'O' && tab[2][2] == 'O') ||
        (tab[0][2] == 'O' && tab[1][1] == 'O' && tab[2][0] == 'O')) {
        printf("__________________________\n");
        printf("Le joueur %c a gagne !!\n", joueur[1]);
        return true;
    } else {
        return false;
    }
}


/**
 *Déroulement de la partie :
 * 1 Pour jouer contre un ordinateur
 * 2 Pour jouer a deux sur un apareil
 * @param tab
 * @param joueur
 */
void partie(char tab[3][3], char joueur[2]) {
    int j;
    bool victoir = false;
    /*Choix du mode de jeux */
    printf("Choisir le mode de jeux : Solo/duo (1,2)\n");
    scanf("%i",&j);
    /*Déroulement d'une partie a 2 */
    if (j == 2) {
        for (int i = 0; i < 9; i++) {
            /*
             *Fait jouer les joueurs chaqu'un leur tour
             * Si i est pair joueur 1 joue
             * Si i est impair joueur 2 joue
             */
            placement_joueur(tab, joueur[i % 2]);
            affichage(tab);
            if (resultat(tab, joueur) == true) {
                /*
                 *Vérifie si quelqu'un a ganger
                 * Si quelqu'un a gagner la partie est fini et la boucle s'arrete ('break')
                 */
                victoir = true;
                break;

            }
            }
        if (victoir != true) {
            printf("Egalite !\n");
            }
        }
    /*Déroulement d'une partie contre un bot */
    if (j == 1) {

        for (int i=0; i<9; i++) {
            /*
             * i est pair le joueur joue
             * i est impair le bot joue
             */
            if (i % 2==0) {
                /*Le joueur joue*/
                placement_joueur(tab, joueur[i % 2]);
                affichage(tab);
            }
            else if (i % 2==1) {
                /*Le bot joue */
                bot(tab, joueur[i % 2]);
                affichage(tab);
            }
            if (resultat(tab, joueur) == true) {
                /*
                 *Vérifie si quelqu'un a ganger
                 * Si quelqu'un a gagner la partie est fini et la boucle s'arrete ('break')
                 */
                victoir = true;
                break;
            }
        }
        if (victoir != true) {
            /*Si personne n'a gagner afficher Egaliter */
            printf("Egalite !\n");
        }
    }
}


int main(void) {
    char tab[3][3];
    char joueur_1 = 'X', joueur_2 = 'O'; /* Choix de symbole utiliser par les joueur  */
    char joueur[2] = {joueur_1, joueur_2};
    srand(time(NULL));

    /* Création du tableau vide */
    for (int i = 0; i < 3; i++) {
        for (int y = 0; y < 3; y++) {
            tab[i][y] = ' ';
        }
    }

    /* Lancement de la Partie  */
    partie(tab,joueur);



    return 0;
}
