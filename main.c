#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/**
*@brief permet de vider la grille
*@param tab tableau 3 x 3
*/
void reseat_grille(char tab[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int y = 0; y < 3; y++) {
            tab[i][y] = ' ';
        }
    }
}

/**
* @brief affiche la grille de morpion
* @param tab 3 x 3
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
*@brief affiche le score des joueurs
*@param score tableau de score
*@param joueur tableau de joueur
*/
void affichage_score(int score[2],char joueur[2]) {
    printf("Score '%c' :  %i | Score '%c' : %i\n",joueur[0],score[0],joueur[1],score[1]);
}

/**
*@brief fonction qui choisi le mode
*@return 1 / 2
*/
int mode(void) {
    int j;
    /*Choix du mode de jeux */
    while (true) {
        /*Protection */
        printf("Choisir le mode de jeux : Solo/duo (1,2)\n");
        scanf("%i",&j);

        if (j == 1 || j == 2) {
            return j;
        }
        else{printf("Le choix est invalide\n");}
    }
}

/**
* @brief joue le coup que le joueur souhaite jouer si il est disponible
* @param tab 3 x 3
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
* @brief un bot qui joue aléatoirement
* @param tab tableau 3x3
* @param joueur caractere d'un joueur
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
    * @brief Condition de victoir des deux joueur
    * @param tab tableau 3x3
    * @param joueur tableau de joueur
    * @param score tableau de score
    * @return true
    */
bool resultat(char tab[3][3],char joueur[2],int score[2]) {
    /*Condition pour que le Joueur 1 gagne */
    if ((tab[0][0] == 'X' && tab[0][1] == 'X' && tab[0][2] == 'X') ||
        (tab[1][0] == 'X' && tab[1][1] == 'X' && tab[1][2] == 'X') ||
        (tab[2][0] == 'X' && tab[2][1] == 'X' && tab[2][2] == 'X') ||
        (tab[0][0] == 'X' && tab[1][0] == 'X' && tab[2][0] == 'X') ||
        (tab[0][1] == 'X' && tab[1][1] == 'X' && tab[2][1] == 'X') ||
        (tab[0][2] == 'X' && tab[1][2] == 'X' && tab[2][2] == 'X') ||
        (tab[0][0] == 'X' && tab[1][1] == 'X' && tab[2][2] == 'X') ||
        (tab[0][2] == 'X' && tab[1][1] == 'X' && tab[2][0] == 'X')) {
        score[0]++;
        printf("__________________________\n");
        printf("Le joueur %c a gagne !!\n",joueur[0]);
        affichage_score(score,joueur);
        printf("__________________________\n");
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
        score[1]++;
        printf("__________________________\n");
        printf("Le joueur %c a gagne !!\n", joueur[1]);
        affichage_score(score,joueur);
        printf("__________________________\n");
        return true;
    } else {
        return false;
    }
}

/**
    * @brief Déroulement de la partie : 1 Pour jouer contre un ordinateur / 2 Pour jouer a deux sur un apareil
    * @param tab tableau 3 x 3
    * @param joueur tableau de joueur
    * @param score tableau de score
    * @param mode resultat de la fonction mode en int
    * @return true
    */
bool partie(char tab[3][3], char joueur[2],int score[2],int mode) {
    bool victoir = false;
    /*Déroulement d'une partie a 2 */
    if (mode == 2) {
        for (int i = 0; i < 9; i++) {
            /*
             *Fait jouer les joueurs chaqu'un leur tour
             * Si i est pair joueur 1 joue
             * Si i est impair joueur 2 joue
             */
            placement_joueur(tab, joueur[i % 2]);
            affichage(tab);
            if (resultat(tab, joueur,score) == true) {
                /*
                 *Vérifie si quelqu'un a ganger
                 * Si quelqu'un a gagner la partie est fini et la boucle s'arrete ('break')
                 */
                victoir = true;
                return true;

            }
            }
        if (victoir != true) {
            printf("__________________________\n");
            printf("Egalite !\n");
            affichage_score(score,joueur);
            printf("__________________________\n");
            return true;
            }
        }
    /*Déroulement d'une partie contre un bot */
    if (mode == 1) {

        for (int i=0; i<9; i++) {
            /*
             * i est pair le joueur joue
             * i est impair le bot joue
             */
            if (i % 2==0) {
                /*Le joueur joue*/
                placement_joueur(tab, joueur[i % 2]);
            }
            else{
                /*Le bot joue */
                bot(tab, joueur[i % 2]);
            }
            affichage(tab);
            if (resultat(tab, joueur,score) == true) {
                /*
                 *Vérifie si quelqu'un a ganger
                 * Si quelqu'un a gagner la partie est fini et la boucle s'arrete ('break')
                 */
                victoir = true;
                return true;
            }
        }
        if (victoir != true) {
            /*Si personne n'a gagner afficher Egaliter */
            printf("__________________________\n");
            printf("Egalite !\n");
            affichage_score(score,joueur);
            printf("__________________________\n");
            return true;
        }
    }
}

/**
     * @brief fait tourner la partie tant que un joueur n'a pas un score de r
     * @param tab tableau 3x3
     * @param joueur tableau de joueur
     * @param score tableau de score
     * @param mode resultat de mode en int
     */
void jouer_rounds(char tab[3][3], char joueur[2], int score[2],int mode) {
    int r;
    printf("Choisir le nombre de victoires pour gagner : ");
    scanf("%i", &r);/*Choisie le nombre de round */

    while (score[0] < r && score[1] < r) {
        reseat_grille(tab);
        partie(tab, joueur, score,mode);
    }
    if (score[0]>=r?
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[0]) :
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[1]));

}


int main(void) {
    char tab[3][3];
    int score[2]={0,0};
    char joueur_1 = 'X', joueur_2 = 'O'; /* Choix de symbole utiliser par les joueur  */
    char joueur[2] = {joueur_1, joueur_2};
    srand(time(NULL));



    /* Lancement de la Partie  */
    reseat_grille(tab);
    jouer_rounds(tab,joueur,score,mode());


    return 0;
}

