#ifndef AGE_DATA
#define AGE_DATA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "commun.h"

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
void vide_buffer1(void);
int existe(Chainon* liste, int age);
void mettre_a_jour(Chainon* liste, int choix_genre, int choix_usager, int age);
Chainon* remplir_liste(FILE* fichier, Chainon* liste);
void calculer_effectifs(Chainon* temp, int choix_genre, int choix_usager, int* nb_homme, int* nb_femme);

void init_graphique(int choix_usager, int choix_precision);
void afficher_age_tranche(int debut, int fin);
void affichage_pyramide_ages(int debut, int fin, int nb_homme, int nb_femme, int total, int choix_precision);
void affichage_graphique_simple(int debut, int fin, int total, int nb_type_selec);
void init_graphique_simple(int choix_genre, int choix_usager);
void affichage_graphique_usagers(int debut, int fin, int total, int nb_conducteurs, int nb_passagers, int nb_pietons, int choix_precision);
void init_graphique_usagers(int choix_genre, int choix_precision);
void fin_graphique_barre(void);

void afficher_age_data(Chainon* liste, int choix_genre, int choix_usager, int choix_graphique, int choix_precision);
void menu_age_data(Chainon* liste);
void liberer_liste(Chainon* liste);

#endif
