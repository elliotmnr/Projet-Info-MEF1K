#ifndef AGE_DATA
#define AGE_DATA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

typedef struct Chainon{
    int age;

    int homme_conducteur;
    int homme_passager;
    int homme_pieton;

    int femme_conducteur;
    int femme_passager;
    int femme_pieton;

    struct Chainon* suivant;
}Chainon;

typedef struct{
    int annee;
    int birth;
    int user_type;
    int gender;
}Ligne_age;

Chainon* ajouter_age(Chainon* liste, int age);
void vide_buffer1();
int existe(Chainon* liste, int age);
void mettre_a_jour(Chainon* liste, int gender, int user_type, int age);
Chainon* remplir_liste(FILE* fichier, Chainon* liste);
void calculer_effectifs(Chainon* temp, int genre, int usagers, int* nb_homme, int* nb_femme);
void init_graphique();
void affichage_graphique_barre(int age, int total, int nb_type_selec);
void fin_graphique_barre();
void afficher_age_data(Chainon* liste, int genre, int usagers);
void menu_age_data(Chainon* liste);
void liberer_liste(Chainon* liste);

#endif