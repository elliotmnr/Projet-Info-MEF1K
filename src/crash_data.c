#include "crash_data.h"

void vide_buffer(){
    while(getchar()!='\n'){
    }
}

Accident* creer_accident(long c){
    Accident* nouveau=malloc(sizeof(Accident));
    if(nouveau==NULL){
        printf("erreur d'alloc\n");
        exit(1);
    }

    if(v==NULL){
        printf("la liste chainee est null");
        return NULL;
    }
    nouveau->vehicule = NULL;
    nouveau->fg=NULL;
    nouveau->fd=NULL;
    nouveau->eq=0;
    nouveau->cle=c;

    return nouveau;
}

Vehicule* creer_vehicule(Ligne2* ligne){
    Vehicule* v = malloc(sizeof(Vehicule));
    if(v == NULL){
        printf("Erreur d'alloc\n");
        exit(1);
    }
    v->id_vehicule = ligne->id_vehicule;
    v->suivant = NULL;
    v->but = ligne->but;
    v->victime = NULL;
    
    return v;
}

Victime* creer_victime(Ligne2* ligne){
    Victime* victime = malloc(sizeof(Victime));
    if(victime == NULL){
        printf("Erreur d'alloc\n");
        exit(1);
    }
    victime->suivant = NULL;
    victime->severite = ligne->severite;
    victime->age = ligne->annee - ligne->naissance;
    victime->genre = ligne->genre;
    victime->type = ligne->type;

    return v;
}

Victime* inserer_victime(Ligne2* ligne, Victime* victime){
    if(victime == NULL){
        victime = creer_victime(ligne);
        return victime;
    }
    else{
        victime->suivant = inserer_victime(ligne, victime->suivant);
    }
}

Vehicule* inserer_vehicule(Ligne2* ligne, Vehicule* v){
    if(v == NULL){
        v = creer_vehicule(ligne);
        v->victime = creer_victime(ligne);
        return v;
    }
    if(v->id_vehicule != ligne->id_vehicule){
        v->suivant = inserer_vehicule(ligne, v->suivant);
    }
    else{
        v->victime = inserer_victime(ligne, creer_victime(ligne));
        return v;
        
    }
    
}



Accident* inserer_accident(Accident* a, Ligne2* ligne, long cle){ 
    //Il faudra sans doute rajouter un h*
    if(a==NULL){
        a = creer_accident(cle);
        a->vehicule = inserer_vehicule(ligne, a->vehicule);
        return a;
    }
    else if(cle < a->cle){
        a->fg = inserer_accident(a->fg, ligne, cle);
    }
    else if(cle > a->cle){
        a->fd = inserer_accident(a->fd, ligne, cle);
    }
    else{
        a->vehicule = inserer_vehicule(ligne, a->vehicule);
        return a;
    }
}

Accident* remplir_AVL (Accident* a, FILE* fichier){ // PROCHAIN TRUC A FAIRE !
    int c;
    Ligne* ligne=malloc(sizeof(Ligne));
    if(ligne==NULL){
        printf("erreur d'alloc\n");
        exit(1);
    }

    Accident* a = NULL;

    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }

    while(fscanf(fichier,"%d;%d;%d;%*d;%d;%d;%d;%d;%d", &(ligne->annee), &(ligne->id_collision), &(ligne->id_vehicule), &(ligne->type), &(ligne->severite), &(ligne->genre), &(ligne->naissance), &(ligne->but)) == 8){
        long cle; 
        cle = ((ligne->annee)*100000000) + (ligne->id_collision);
        inserer(a,ligne,cle);
        //Equilibrer l'AVL à chaque insertion (soit ici soit dans insertion soit via autre fonction
       
    }


    return;
}


Accident* rotation_droite (){ // A remettre au dessus de remplir_avl
    if(a==NULL || a->fd==NULL){
        return a;
    }
    Accident* pivot=a->fg;
    int a_eq=a->eq;
    int p_eq=pivot->eq;

    a->fg=pivot->fd;
    pivot->fd=a;

    a->eq -= min(p_eq,0)+1;
    pivot->eq=max(max((a_eq)+2 , (a_eq)+(p_eq)+2) , (p_eq) +1 );

    return pivot;
}


Accident* rotation_gauche (Accident* a){ // A remettre au dessus de remplir_avl
    if(a==NULL || a->fd==NULL){
        return a;
    }
    Accident* pivot=a->fd;
    int a_eq=a->eq;
    int p_eq=pivot->eq;

    a->fd=pivot->fg;
    pivot->fg=a;

    a->eq -= max(p_eq,0)-1;
    pivot->eq=min(min((a_eq)-2 , (a_eq)+(p_eq)-2) , (p_eq) -1 );

    return pivot;
}


Accident* equilibrage(Accident* a){//A remettre au dessus de remplir_avl (en dessous des rotations)
    if(a==NULL){
        return NULL;
    }

    if(a->eq >= 2){
        if(a->fd->eq <0){
            a->fd=rotation_droite(a->fd);
        }
        
        return rotation_gauche(a);
        
    }
    else if(a->eq<=-2){
        if(a->fg->eq>0){
            a->fg=rotation_gauche(a->fg);
        }
        return rotation_droite(a);
    }

    return a;
}

