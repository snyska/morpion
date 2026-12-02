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
            if(tab[y][0] == joueur[i] && tab[y][1] == joueur[i] && tab[y][2] == ' '){tab[y][2]=player; printf("le bot a jouer %i,%i\n", y, 2);return true;}
            if(tab[y][2] == joueur[i] && tab[y][1] == joueur[i] && tab[y][0] == ' '){tab[y][0]=player; printf("le bot a jouer %i,%i\n", y, 0);return true; }
            if(tab[y][0] == joueur[i] && tab[y][2] == joueur[i] && tab[y][1] == ' '){tab[y][1]=player; printf("le bot a jouer %i,%i\n", y, 1);return true;}

            if(tab[0][y] == joueur[i] && tab[1][y] == joueur[i] && tab[2][y] == ' '){tab[2][y]=player; printf("le bot a jouer %i,%i\n", 2, y);return true;}
            if(tab[2][y] == joueur[i] && tab[1][y] == joueur[i] && tab[0][y] == ' '){tab[0][y]=player; printf("le bot a jouer %i,%i\n", 0, y);return true;}
            if(tab[0][y] == joueur[i] && tab[2][y] == joueur[i] && tab[1][y] == ' '){tab[1][y]=player; printf("le bot a jouer %i,%i\n", 1, y);return true;}
        }
        /*Contre ou gagne diagonal*/
        if (tab[0][0] == joueur[i] && tab[1][1] == joueur[i] && tab[2][2] == ' '){tab[2][2]=player; printf("le bot a jouer %i,%i\n", 2, 2);return true;}
        if (tab[2][2] == joueur[i] && tab[1][1] == joueur[i] && tab[0][0] == ' '){tab[0][0]=player; printf("le bot a jouer %i,%i\n", 0, 0);return true;}
        if (tab[2][2] == joueur[i] && tab[0][0] == joueur[i] && tab[1][1] == ' '){tab[1][1]=player; printf("le bot a jouer %i,%i\n", 1, 1);return true;}

        if (tab[0][2] == joueur[i] && tab[1][1] == joueur[i] && tab[2][0] == ' '){tab[2][0]=player; printf("le bot a jouer %i,%i\n", 2, 0);return true;}
        if (tab[2][0] == joueur[i] && tab[1][1] == joueur[i] && tab[0][2] == ' '){tab[0][2]=player; printf("le bot a jouer %i,%i\n", 0, 2);return true;}
        if (tab[2][0] == joueur[i] && tab[0][2] == joueur[i] && tab[1][1] == ' '){tab[1][1]=player; printf("le bot a jouer %i,%i\n", 1, 1);return true;}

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
     * @brief demande le nombre de rounds
     * @return
     */
int rounds(void) {
    int r;
    printf("Choisir le nombre de victoires pour gagner : ");
    scanf("%i", &r);/*Choisie le nombre de round */
    return r;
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
                return true;}
        }
    }
    return false;
}

/**
 * @brief Deroulement de la partie jusqu'au nombre de victoires vise
 * @param tab Tableau 3 x 3
 * @param joueur Tableau des symboles des joueurs
 * @param round Nombre de victoires pour gagner
 * @param score Tableau des scores
 * @param mode 1 pour Solo (bot), 2 pour Duo
 * @param difficulter 1 pour Facile, 2 pour Difficile
 * @return true une fois la partie terminee
 */
bool partie(char tab[3][3], char joueur[2], int round, int score[2], int mode, int difficulter) {
    int manches_jouees = 0;

    while (score[0] < round && score[1] < round) {
        manches_jouees++;
        int start = (manches_jouees - 1) % 2;
        char player[2] = { joueur[start], joueur[1 - start] };
        bool manche_terminee = false;

        reseat_grille(tab);
        printf("\n--- Manche %d ---\n", manches_jouees);
        affichage(tab);

        for (int i = 0; i < 9; i++) {
            char symbole_actif = player[i % 2];

            if (mode == 2) {
                placement_joueur(tab, symbole_actif);
            } else {
                /* En solo, joueur[0] ('X') est l'humain et joueur[1] ('O') est le bot */
                if (symbole_actif == joueur[0]) {
                    placement_joueur(tab, symbole_actif);
                } else if (difficulter == 1) {
                    bot_t1(tab, symbole_actif);
                } else {
                    bot_t2(tab, symbole_actif, joueur);
                }
            }

            affichage(tab);
            if (resultat(tab, joueur, score)) {
                manche_terminee = true;
                break;
            }
        }

        if (!manche_terminee) {
            printf("__________________________\n");
            printf("Egalite !\n");
            affichage_score(score, joueur);
            printf("__________________________\n");
        }
    }

    if (score[0] >= round) {
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[0]);
    } else {
        printf("\n=== VICTOIRE FINALE DU JOUEUR %c ===\n", joueur[1]);
    }
    return true;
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
    int r=rounds();


    /* Lancement de la Partie  */
    reseat_grille(tab);
    partie(tab,joueur,r,score,m,d);


    return 0;
}
