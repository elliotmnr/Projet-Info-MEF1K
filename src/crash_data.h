#ifndef CRASH_DATA
#define CRASH_DATA

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

typedef struct{
    short annee;
    short naissance;
    short type;
    short genre;
    int id_collision;
    int id_vehicule;
    short severite;
    short but;

}Ligne2;

typedef struct Victime{
    struct Victime* suivant;
    short type;
    short genre;
    short severite;
    short age;

}Victime;// liste chainee 2

typedef struct Vehicule{
    int id_vehicule; //identifiant d'un vehicule
    struct Vehicule* suivant;
    Victime* victime;
    int but;//purpose

}Vehicule;//liste chainee 1


typedef struct Accident{
    long cle; //identifiant d'une collision comportant l'annee (incluant plusieurs meme vehicule potentiellement)
    struct Accident* fg;
    struct Accident* fd;
    Vehicule* vehicule; 
    short eq ;
    int h;

}Accident;// AVL principal

//Fonctions crash_data.c
int min2(int a, int b);
int max2(int a, int b);
void liberer_victime(Victime* v);
void liberer_vehicule(Vehicule* v);
void liberer_AVL(Accident* a);
Accident* creer_accident(long c);
Vehicule* creer_vehicule(Ligne2* ligne);
Victime* creer_victime(Ligne2* ligne);
Accident* rotation_droite (Accident* a);
Accident* rotation_gauche (Accident* a);
Accident* equilibrage(Accident* a);
Victime* inserer_victime(Ligne2* ligne, Victime* victime);
Vehicule* inserer_vehicule(Ligne2* ligne, Vehicule* v);
Accident* inserer_accident(Accident* a, Ligne2* ligne, long cle, int* h);
Accident* remplir_AVL (Accident* a, FILE* fichier);

//fonctions affichage_crash.c
int choix_collision();
Accident* rechercher_accident(Accident* a, long cle);
void afficher_vehicule(Vehicule* vehicule);
void afficher_victimes(Victime* victime);
void affichage_donnees_avl(Accident* a, long cle);


#endif
