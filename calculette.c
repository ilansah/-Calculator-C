#include <stdio.h>
#include <stdlib.h>

//FILE* mon_fichier;
//char mon_caractere;

typedef enum e_operateur{PLUS, MOINS, FOIS, DIVISE, MODULO}t_operateur;

typedef struct s_analyseur{
    FILE* le_fichier;
    char le_caractere;
    int le_nombre;
    t_operateur l_operateur;
}t_analyseur;

void expression(t_analyseur* analyseur);

void lire_caractere(t_analyseur* analyseur){
    analyseur->le_caractere = fgetc(analyseur->le_fichier);
    printf("%c", analyseur->le_caractere); // 
}

int est_espace(t_analyseur* analyseur){
    return analyseur->le_caractere == ' ' || analyseur->le_caractere == '\t' || analyseur->le_caractere == '\n' || analyseur->le_caractere == '\r'; 
}

void passer_espace(t_analyseur* analyseur){
    while(est_espace(analyseur)){
        lire_caractere(analyseur);
    }
}

void amorcer_lecture(t_analyseur* analyseur, char* nom_fichier){
    analyseur->le_fichier = fopen(nom_fichier, "r");
    if(analyseur->le_fichier == NULL){
        exit(1);
    }
    lire_caractere(analyseur);
    passer_espace(analyseur);
}

void consommer_caractere(t_analyseur* analyseur, char attendu){
    if(analyseur->le_caractere != attendu){
        printf("caractere trouve : %c, caractere attendu : %c\n", analyseur->le_caractere, attendu);
        exit(-1);
    }
    lire_caractere(analyseur);
}

int est_op_add(t_analyseur* analyseur){
    return analyseur->le_caractere == '+' || analyseur->le_caractere == '-';
}

int est_op_mult(t_analyseur* analyseur){
    return analyseur->le_caractere == '*' || analyseur->le_caractere == '/' || analyseur->le_caractere == '%';
}

int est_chiffre_nul(t_analyseur* analyseur){
    return analyseur->le_caractere == '0';
}

int est_par_ouvr(t_analyseur* analyseur){
    return analyseur->le_caractere == '(';
}

int est_chiffre_non_nul(t_analyseur* analyseur){
    return '1' <= analyseur->le_caractere && analyseur->le_caractere <= '9'; 
}

int est_chiffre(t_analyseur* analyseur){
    return '0' <= analyseur->le_caractere && analyseur->le_caractere <= '9'; 
    //return est_chiffre_non_nul() || est_chiffre_nul();
}

void op_add(t_analyseur* analyseur){
    if(analyseur->le_caractere == '+'){
        analyseur->l_operateur = PLUS;
        consommer_caractere(analyseur, '+');
    }else if(analyseur->le_caractere == '-'){
        analyseur->l_operateur = MOINS;
        consommer_caractere(analyseur, '-');
    }else{
        printf("op add attendu, [%c] trouve\n", analyseur->le_caractere);
        exit(-1);
    }
    passer_espace(analyseur);
}

void chiffre_non_nul(t_analyseur* analyseur){
    if (est_chiffre_non_nul(analyseur)){
        analyseur->le_nombre = analyseur->le_caractere - '0';
        consommer_caractere(analyseur, analyseur->le_caractere);
    }else{
        printf("chiffre non nul attendu, [%c] trouve\n", analyseur->le_caractere);
        exit(-1);
    }
}

void sequence_chiffres(t_analyseur* analyseur){
    while(est_chiffre(analyseur)){
        analyseur->le_nombre *= 10;
        analyseur->le_nombre += analyseur->le_caractere - '0';
        consommer_caractere(analyseur, analyseur->le_caractere);
    }
}

void op_mult(t_analyseur* analyseur){
    if(analyseur->le_caractere == '*'){
        analyseur->l_operateur = FOIS;
        consommer_caractere(analyseur, '*');
    }else if (analyseur->le_caractere == '/'){
        analyseur->l_operateur = DIVISE;
        consommer_caractere(analyseur, '/');
    }else if (analyseur->le_caractere == '%'){
        analyseur->l_operateur = MODULO;
        consommer_caractere(analyseur, '%');
    }else{
        printf("op mult attendu, [%c] trouve\n", analyseur->le_caractere);
        exit(-1);
    }
    passer_espace(analyseur);
}

void nombre_non_signe(t_analyseur* analyseur){
    if(est_chiffre_nul(analyseur)){
        analyseur->le_nombre = 0;
        consommer_caractere(analyseur, '0');
    }else if(est_chiffre_non_nul(analyseur)){
        chiffre_non_nul(analyseur);
        sequence_chiffres(analyseur);
    }else{
        printf("non non signe attendu, [%c] trouve", analyseur->le_caractere);
        exit(-1);
    }
}

void nombre(t_analyseur* analyseur){
    char mon_opposition = 0;
    if(analyseur->le_caractere == '-'){
        consommer_caractere(analyseur, '-');
        passer_espace(analyseur);
        mon_opposition = 1;
    }
    if(est_par_ouvr(analyseur)){
        consommer_caractere(analyseur, '(');
        passer_espace(analyseur);
        expression(analyseur);
        consommer_caractere(analyseur, ')');
    }else{
        nombre_non_signe(analyseur);
    }
    if(mon_opposition){
        analyseur->le_nombre = - analyseur->le_nombre;
    }
    passer_espace(analyseur);
}

void facteur(t_analyseur* analyseur){
    nombre(analyseur);
}

void terme(t_analyseur* analyseur){
    facteur(analyseur);
    int mon_premier_facteur = analyseur->le_nombre;
    while(est_op_mult(analyseur)){
        op_mult(analyseur);
        t_operateur mon_operateur = analyseur->l_operateur;
        facteur(analyseur);
        int mon_second_facteur = analyseur->le_nombre;
        switch(mon_operateur){
            case FOIS:
                mon_premier_facteur *= mon_second_facteur;
                break;
            case DIVISE:
                mon_premier_facteur /= mon_second_facteur;
                break;
            case MODULO:
                mon_premier_facteur %= mon_second_facteur;
                break;
            default:
                printf("erreur impossible : %d\n", mon_operateur);
        }
    }
    analyseur->le_nombre = mon_premier_facteur;
}

void expression(t_analyseur* analyseur){
    terme(analyseur);
    int mon_premier_terme = analyseur->le_nombre;
    while(est_op_add(analyseur)){
        op_add(analyseur);
        t_operateur mon_operateur = analyseur->l_operateur;
        terme(analyseur);
        int mon_second_terme = analyseur->le_nombre;
        if(mon_operateur == PLUS){
            mon_premier_terme += mon_second_terme;
        }else{
            mon_premier_terme -= mon_second_terme;
        }
    }
    analyseur->le_nombre = mon_premier_terme;
}

void calcul(t_analyseur* analyseur){
    expression(analyseur);
    printf(" %d", analyseur->le_nombre);
    consommer_caractere(analyseur, '=');
    passer_espace(analyseur);
}

void salve(t_analyseur* analyseur){
    while(analyseur->le_caractere != EOF){
        calcul(analyseur);
    }
}

void terminer_analyseur(t_analyseur* analyseur){
    fclose(analyseur->le_fichier);
}

int main(int argc, char** argv){
    t_analyseur mon_analyseur;
    if(argc != 2){
        printf("Usage : %s <nom_fichier>", argv[0]);
    }
    amorcer_lecture(&mon_analyseur, argv[1]);
    salve(&mon_analyseur);
    terminer_analyseur(&mon_analyseur);
    return 0;
}


