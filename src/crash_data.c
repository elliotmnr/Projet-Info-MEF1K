#include "crash_data.h"
#include "commun.h"


int min2(int a, int b){ //Fonction qui renvoie le minimum entre deux entiers
    if(a<b){
        return a;
    }
    return b; 
}

int max2(int a, int b){ //Fonction qui renvoie le maximum entre deux entiers
    if(a>b){
        return a;
    }
    return b; 
}

void liberer_victime(Victime* v){ //Libere la memoire de toutes les victimes presentes dans un vehicule
    Victime* tampon;
    while(v != NULL){
        tampon = v;
        v = v->suivant;
        free(tampon);
    }
}

void liberer_vehicule(Vehicule* v){ //Libere la memoire de tous les vehicules presents dans un accident
    Vehicule* tampon;
    while(v != NULL){
        liberer_victime(v->victime);
        tampon = v;
        v = v->suivant;
        free(tampon);
    }
}

void liberer_AVL(Accident* a){ //Libere tous les accidents de l'AVL
    if(a == NULL){
        return;
    }
    liberer_AVL(a->fg);
    liberer_AVL(a->fd);
    liberer_vehicule(a->vehicule);
    free(a);
}


Accident* creer_accident(long c){ //Initialisation d'un accident vide avec sa cle (ANNEE+id_collision)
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

Vehicule* creer_vehicule(Ligne2* ligne){ //Initialisation d'un vehicule vide avec l'identifiant du vehicule et son but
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

Victime* creer_victime(Ligne2* ligne){ //Creation d'une victime a partir d'une ligne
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

    a->eq = a_eq - min2(p_eq, 0) + 1;                                //Formule pour l'equilibrage de la rotation droite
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

    a->eq = a_eq - max2(p_eq, 0)-1;                                    //Formule pour l'equilibrage de la rotation gauche
    pivot->eq = min2(min2((a_eq)-2 , (a_eq)+(p_eq)-2) , (p_eq) -1 );

    return pivot;
}

Accident* equilibrage(Accident* a){ //Decide des rotations a realiser selon le facteur d'equilibre
    if(a==NULL){
        return NULL;
    }

    if(a->eq >= 2){ 
        if(a->fd->eq <0){                //Si le signe est different, rotation double gauche
            a->fd=rotation_droite(a->fd);
        }
        
        return rotation_gauche(a);
        
    }
    else if(a->eq<=-2){
        if(a->fg->eq>0){                //Si le signe est different, rotation double droite
            a->fg=rotation_gauche(a->fg);
        }
        return rotation_droite(a);
    }

    return a;
}

Victime* inserer_victime(Ligne2* ligne, Victime* victime){
    if(victime == NULL){             //Si on arrive au bout de la liste chainee
        return creer_victime(ligne);
    }
    else{                            //Sinon on insere la victime au chainon suivant
        victime->suivant = inserer_victime(ligne, victime->suivant);
        return victime;
    }
}

Vehicule* inserer_vehicule(Ligne2* ligne, Vehicule* v){
    if(v == NULL){                         //Si on arrive au bout de la liste chainee sans avoir trouve le vehicule concerne
        v = creer_vehicule(ligne);         //Creation d'un nouveau vehicule
        v->victime = creer_victime(ligne); //On insere directement la victime dans ce nouveau vehicule
        return v;
    }
    if(v->id_vehicule != ligne->id_vehicule){            //Si ce n'est pas le bon vehicule
        v->suivant = inserer_vehicule(ligne, v->suivant); //On insere le vehicule au suivant
        return v;
    }
    else{                                                //Si le vehicule existe deja
        v->victime = inserer_victime(ligne, v->victime); //On place seulement la victime dans le vehicule existant
        return v;
        
    }
    
}


Accident* inserer_accident(Accident* a, Ligne2* ligne, long cle, int* h){ 
    if(a==NULL){                                            //Si l'AVL est vide ou qu'on est au niveau d'une feuille sans trouver le bon accident
        a = creer_accident(cle);                            //On creer le nouvel accident
        a->vehicule = inserer_vehicule(ligne, a->vehicule); //Insertion du vehicule de la ligne
        
        *h = 1;                                             //Nouveau noeud donc h est incremente de 1
        return a;
    }
    else if(cle < a->cle){                                  //Si la cle est plus petite, on va a gauche
        a->fg = inserer_accident(a->fg, ligne, cle,h);
        *h = -(*h);                                         //On inverse la valeur du h (convention)
    }
    else if(cle > a->cle){                                  //Si la cle est plus grande, on va a droite
        a->fd = inserer_accident(a->fd, ligne, cle,h);
    }
    else{                                                   //Si c'est la meme cle on insere le vehicule dans ce noeud sans en cree un nouveau
        a->vehicule = inserer_vehicule(ligne, a->vehicule);
        *h = 0;                                             //h reste inchange, pas besoin d'equilibrer
        return a;
    }
    //PARTIE EQUILIBRAGE
    if(*h != 0){                         //Si l'equilibre a change
        a->eq += *h;
        a = equilibrage(a);              //On fait les rotation necessaire

        if(a->eq == 0){                  //Si l'equilibre est retabli
            *h = 0;                      //h revient a la normale
        }
        else{                            //Sinon h reste a 1 (il remonte au pere)
            *h = 1;
        }
    }
    return a;
}



Accident* remplir_AVL (Accident* a, FILE* fichier){ //Fonction principale
    int c;
    Ligne2* ligne=malloc(sizeof(Ligne2));
    if(ligne==NULL){
        printf("erreur d'alloc\n");
        exit(1);
    }

    int h = 0;
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }
    //Lecture de la ligne par comprehension selon si on veut un long (%ld), un int (%d), un short (%hd) ou on ignore la valeur (%*d)
    while(fscanf(fichier,"%hd;%d;%d;%*d;%hd;%hd;%hd;%hd;%hd", &(ligne->annee), &(ligne->id_collision), &(ligne->id_vehicule), &(ligne->type), &(ligne->severite), &(ligne->genre), &(ligne->naissance), &(ligne->but)) == 8){
        long cle; 
        cle = (((long)ligne->annee)*100000000) + (ligne->id_collision); // Creation de la cle
        h = 0;
        a = inserer_accident(a,ligne,cle,&h); // On insere dans un accident la ligne ou on cree l'accident
       
    }
    free(ligne);  //On libere la ligne une fois le fichier parcouru


    return a;
}






