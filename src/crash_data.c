#include "crash_data.h"
#include "vide_buffer.h"


int min2(int a, int b){
    if(a<b){
        return a;
    }
    return b; 
}

int max2(int a, int b){
    if(a>b){
        return a;
    }
    return b; 
}

void liberer_victime(Victime* v){
    Victime* tampon;
    while(v != NULL){
        tampon = v;
        v = v->suivant;
        free(tampon);
    }
}

void liberer_vehicule(Vehicule* v){
    Vehicule* tampon;
    while(v != NULL){
        liberer_victime(v->victime);
        tampon = v;
        v = v->suivant;
        free(tampon);
    }
}

void liberer_AVL(Accident* a){
    if(a == NULL){
        return;
    }
    liberer_AVL(a->fg);
    liberer_AVL(a->fd);
    liberer_vehicule(a->vehicule);
    free(a);
}


Accident* creer_accident(long c){
    Accident* nouveau=malloc(sizeof(Accident));
    if(nouveau==NULL){
        printf("erreur d'alloc\n");
        exit(1);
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

    return victime;
}

Accident* rotation_droite (Accident* a){
    if(a == NULL || a->fg == NULL){
        return a;
    }
    Accident* pivot=a->fg;
    int a_eq = a->eq;
    int p_eq = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->eq = a_eq - min2(p_eq, 0) + 1;
    pivot->eq = max2(max2((a_eq)+2 , (a_eq)+(p_eq)+2) , (p_eq) +1 );

    return pivot;
}

Accident* rotation_gauche (Accident* a){ 
    if(a==NULL || a->fd==NULL){
        return a;
    }
    Accident* pivot=a->fd;
    int a_eq=a->eq;
    int p_eq=pivot->eq;

    a->fd=pivot->fg;
    pivot->fg=a;

    a->eq = a_eq - max2(p_eq, 0)-1;
    pivot->eq = min2(min2((a_eq)-2 , (a_eq)+(p_eq)-2) , (p_eq) -1 );

    return pivot;
}

Accident* equilibrage(Accident* a){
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

Victime* inserer_victime(Ligne2* ligne, Victime* victime){
    if(victime == NULL){
        return creer_victime(ligne);
    }
    else{
        victime->suivant = inserer_victime(ligne, victime->suivant);
        return victime;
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
        return v;
    }
    else{
        v->victime = inserer_victime(ligne, v->victime);
        return v;
        
    }
    
}


Accident* inserer_accident(Accident* a, Ligne2* ligne, long cle, int* h){ 
    //Il faudra sans doute rajouter un h*
    if(a==NULL){
        a = creer_accident(cle);
        a->vehicule = inserer_vehicule(ligne, a->vehicule);
        
        *h = 1;
        return a;
    }
    else if(cle < a->cle){
        a->fg = inserer_accident(a->fg, ligne, cle,h);
        *h = -(*h);
    }
    else if(cle > a->cle){
        a->fd = inserer_accident(a->fd, ligne, cle,h);
    }
    else{
        a->vehicule = inserer_vehicule(ligne, a->vehicule);
        *h = 0;
        return a;
    }

    if(*h != 0){
        a->eq += *h;
        a = equilibrage(a);

        if(a->eq == 0){
            *h = 0;
        }
        else{
            *h = 1; // BUG ICI
        }
    }
    return a;
}

Accident* remplir_AVL (Accident* a, FILE* fichier){ 
    int c;
    Ligne2* ligne=malloc(sizeof(Ligne2));
    if(ligne==NULL){
        printf("erreur d'alloc\n");
        exit(1);
    }

    int h = 0;
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }

    while(fscanf(fichier,"%hd;%d;%d;%*d;%hd;%hd;%hd;%hd;%hd", &(ligne->annee), &(ligne->id_collision), &(ligne->id_vehicule), &(ligne->type), &(ligne->severite), &(ligne->genre), &(ligne->naissance), &(ligne->but)) == 8){
        long cle; 
        cle = (((long)ligne->annee)*100000000) + (ligne->id_collision);
        h = 0;
        a = inserer_accident(a,ligne,cle,&h);
       
    }
    free(ligne);


    return a;
}






