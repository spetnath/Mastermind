#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

/*Definition des couleurs*/
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"

//Fonction de saisie sécurisée
int demande_chiffre(int position, int taille) { 
    bool chiffre_ok;
    int res;
    int chiffre;

    chiffre_ok = false;
    while (chiffre_ok == false) {
        if (position == 1) {
            printf("Veuillez saisir le 1er chiffre : ");
        }
        else {
            printf("Veuillez saisir le %deme : ", position);
        }

        while ((getchar()) != '\n'); //Vide le buffer
        res = scanf(" %d", &chiffre);
        if (chiffre >= 0 && chiffre <= taille) {
            chiffre_ok = true;
        }

        if (res > 0) {
            if (chiffre < 0 || chiffre > taille) {
                // Contrôle de la grandeur du chiffre
                printf("%sSaisie incorrecte, veuillez saisir un chiffre entre 0 et %d%s\n", RED, taille, RESET);
            }
        }
        else {
            printf("%sSaisie incorrecte, veuillez saisir un chiffre entre 0 et %d%s\n",RED, taille, RESET);
        }
    }

    return chiffre;
}

int main(void) {
    printf("Bonjour,\nBienvenue sur Mastermind.\nLe but du jeu est de trouver le bon code.\n%sFacile : 4 chiffres (0-4) /10 essais\n%sMoyenne : 6 chiffres (0-6) /15 essais\n%sDifficile : 8 chiffres (0-8) /20 essais%s\n", GREEN, YELLOW, RED, RESET);
    int dif, correct = 0, places = 0, essai = 0, taille = 0, j = 0;
    printf("Choisissez une difficulte : %sFacile (1), %sMoyenne (2), %sDifficile (3)%s : ", GREEN, YELLOW, RED, RESET); //Choix de la difficulté
    scanf("%d", &dif);
    printf("\n");

    //Verification de la saisie pour la difficulté
    while (dif < 1 || dif > 3) {
        printf("%sSaisie incorrecte, veuillez choisir une valeur entre 1 et 3 :%s ", RED, RESET);
        while ((getchar()) != '\n'); //Vide le buffer
        scanf("%d", &dif);
    }

    switch (dif)
    {
    case 1: essai = 10, taille = 4;
        break;
    case 2: essai = 15, taille = 6;
        break;
    case 3: essai = 20, taille = 8;
        break;
    }
    srand(time(NULL));
    int tab[10], nbr[10], check[10] = { 0 };
    int i = 0;

    //Initialisation aléatoire des valeurs du tableaux
    for (i = 0; i < taille; i++) { 
        tab[i] = rand() % (taille + 1);
    }

    do {
        places = 0;
        correct = 0;
        essai = essai - 1;
        j = 0;

            //Demande le code au joueur
            printf("Veuillez entrer un code compose de %d chiffres entre 0 et %d\n", taille, taille);
            for (i = 1; i <= taille; i++) {
                nbr[i - 1] = demande_chiffre(i, taille);

            }

            //Calcul du nombre de chiffres corrects
            for (i = 0; i < taille; i++) {
                j = 0;
                do {
                    if (nbr[i] == tab[j] && check[j] == 0) {
                        correct = correct + 1;
                        check[j] = 1;
                        break;
                    }
                    j = j + 1;
                } while (j <= taille);
            }
            //Calcul du nombre de chiffres biens placés
            for (i = 0; i < taille; i++) { 
                if (nbr[i] == tab[i]) {
                    places = places + 1;
                }
            }
            // Réinitialisation du tableau check pour la prochaine itération
            for (i = 0; i < taille; i++) {
                check[i] = 0;
            }
            //Calcul du nombre de chiffres mals placés
            correct = correct - places;
            printf("Votre code est : ");
            for (i = 0; i < taille; i++) {
                printf("%d", nbr[i]);
            }
            printf("\n%sIl y a %d chiffres mal(s) place(s) et %d bien(s) place(s)%s\n\n",MAGENTA, correct, places, RESET);
            if (essai > 0){
                printf("%sIl vous reste %d essais.%s\n\n", YELLOW, essai, RESET);
            }
    } while (places != taille && essai > 0);

    if (places == taille) {
        printf("%sBravo, vous avez trouvé le code !%s\n", GREEN, RESET);
    }
    else {
        printf("%sDesole, vous avez epuise tous les essais. Le code etait : %s", RED, GREEN);
        //Impression du code
        for (i = 0; i < taille; i++) {
            printf("%d", tab[i]);
        }
        printf("%s\n", RESET);
    }

    return 0;
}

