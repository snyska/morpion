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
bool bot_t1(char tab[3][3],char joueur) {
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
 * @briel bot qui ne joue pas aleatoirement mais de manière un peu reflechis
 * @param tab tableau 3x3
 * @param player caractere d'un joueur
 * @param joueur tableau de joueur
 * @return
 */
bool bot_t2(char tab[3][3],char player , char joueur[2] ){
    for (int i=1; i>=0;i--){
        for (int y=0; y<3;y++) {
            /*Contre ou gagne linéaire*/
            if(tab[y][0] == joueur[i] && tab[y][1] == joueur[i] && tab[y][2] == ' '){tab[y][2]=player;return true;}
            if(tab[y][2] == joueur[i] && tab[y][1] == joueur[i] && tab[y][0] == ' '){tab[y][0]=player;return true;}
            if(tab[y][0] == joueur[i] && tab[y][2] == joueur[i] && tab[y][1] == ' '){tab[y][1]=player;return true;}

            if(tab[0][y] == joueur[i] && tab[1][y] == joueur[i] && tab[2][y] == ' '){tab[2][y]=player;return true;}
            if(tab[2][y] == joueur[i] && tab[1][y] == joueur[i] && tab[0][y] == ' '){tab[0][y]=player;return true;}
            if(tab[0][y] == joueur[i] && tab[2][y] == joueur[i] && tab[1][y] == ' '){tab[1][y]=player;return true;}
        }
        /*Contre ou gagne diagonal*/
        if (tab[0][0] == joueur[i] && tab[1][1] == joueur[i] && tab[2][2] == ' '){tab[2][2]=player;return true;}
        if (tab[2][2] == joueur[i] && tab[1][1] == joueur[i] && tab[0][0] == ' '){tab[0][0]= player;return true;}
        if (tab[2][2] == joueur[i] && tab[0][0] == joueur[i] && tab[1][1] == ' '){tab[1][1]= player;return true;}

        if (tab[0][2] == joueur[i] && tab[1][1] == joueur[i] && tab[2][0] == ' '){tab[2][0]=player;return true;}
        if (tab[2][0] == joueur[i] && tab[1][1] == joueur[i] && tab[0][2] == ' '){tab[0][2]= player;return true;}
        if (tab[2][0] == joueur[i] && tab[0][2] == joueur[i] && tab[1][1] == ' '){tab[1][1]= player;return true;}

    }
    return bot_t1(tab, player);
}

/**
 * @brief Choix de difficulté entre les botes
 * @return
 */
int difficulter(void) {
    int d;
    /*Choix de la difficulter  */
    while (true) {
        /*Protection */
        printf("Choisir la difficulter du bot : Facile/Difficile (1,2)\n");
        scanf("%i",&d);

        if (d == 1 || d == 2) {
            return d;
        }
        else{printf("Le choix est invalide\n");}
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
    bool gagner= false;
    for (int i=0; i<2;i++){
        for (int y=0 ;y<3;y++){
            if (tab[y][0] == joueur[i] && tab[y][1] == joueur[i] && tab[y][2] == joueur[i] ||
            tab[0][y] == joueur[i] && tab[1][y] == joueur[i] && tab[2][y] == joueur[i]){
                gagner = true; }

            if (tab[0][0] == joueur[i] && tab[1][1] == joueur[i] && tab[2][2] == joueur[i] ||
            tab[0][2] == joueur[i] && tab[1][1] == joueur[i] && tab[2][0] == joueur[i]){
                gagner =true;}

            if (gagner){
                score[i]++;
                printf("__\n");
                printf("Le joueur %c a gagne !!\n",joueur[i]);
                affichage_score(score,joueur);
                printf("__\n");
                return true;
            }
        }
    }
    return false;
}


/**
    * @brief Déroulement de la partie : 1 Pour jouer contre un ordinateur / 2 Pour jouer a deux sur un apareil
    * @param tab tableau 3 x 3
    * @param joueur tableau de joueur
    * @param score tableau de score
    * @param mode resultat de la fonction mode en int
    * @return true
    */
bool partie(char tab[3][3], char joueur[2],int score[2],int mode,int difficulter) {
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
                if (difficulter == 1) {
                    /*Le bot joue */
                    bot_t1(tab, joueur[i % 2]);
                }
                else {
                    bot_t2(tab, joueur[i%2],joueur);
                }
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
void jouer_rounds(char tab[3][3], char joueur[2], int score[2],int mode,int difficulter) {
    int r;
    printf("Choisir le nombre de victoires pour gagner : ");
    scanf("%i", &r);/*Choisie le nombre de round */

    while (score[0] < r && score[1] < r) {
        reseat_grille(tab);
        partie(tab, joueur, score,mode,difficulter);
    }
    if (score[0]>=r?
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[0]) :
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[1]));

}


int main(void) {
    srand(time(NULL));
    char tab[3][3];
    int score[2]={0,0};
    char player_1 = 'X', player_2 = 'O'; /* Choix de symbole utiliser par les joueur  */
    char joueur[2] = {player_1, player_2};
    /*initialisation du mode et de la difficulter si besoin*/
    int m=mode();
    int d=0;
    if (m == 1) {
        d=difficulter();
    }


    /* Lancement de la Partie  */
    reseat_grille(tab);
    jouer_rounds(tab,joueur,score,m,d);


    return 0;
}
