#ifndef AGE_DATA
#define AGE_DATA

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
}Accident;// AVL principal


void vide_buffer();




#endif