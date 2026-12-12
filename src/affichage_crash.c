#include "crash_data.h"
#include "commun.h"



int choix_collision(){ //Demande a l'utilisateur un nombre qui correspond a l'id_collision
    int verif = 0;
    int id_collision = -1;
    char fin = '\n';
    do{
        printf("Quel numero de collision voulez-vous observer ?\n");
        verif = scanf("%d%c",&id_collision, &fin);
        if(verif == EOF){
            continuer = 0;
            break;
        }
        if(verif != 2 || fin != '\n' || id_collision <= 0 || id_collision >= 2000000){
            if(verif <= 0 || fin != '\n'){
                vide_buffer();
            }
            couleur("31");
            printf("Choix invalide !\n");
            couleur("0");
            id_collision = -1;
        }
    }while(id_collision <=0);
    
    return id_collision;
}

Accident* rechercher_accident(Accident* a, long cle){ //On parcours l'AVL pour trouver l'accident a partir de sa cle s'il existe
    if(a == NULL){
        couleur("31"); //ROUGE
        printf("Il n'y a pas d'accident qui ait pour cle : %ld\n",cle);
        couleur("0");
        return NULL; 
    }
    else if(cle < a->cle){
        return rechercher_accident(a->fg, cle);
    }
    else if(cle > a->cle){
        return rechercher_accident(a->fd, cle);
    }
    else{
        return a;
    }
}


void afficher_vehicule(Vehicule* vehicule){ //Affichage du vehicule avec les victimes qu'il contient
    if(vehicule == NULL){
        couleur("31"); //ROUGE
        printf("Pas de vehicule implique (probleme !)\n");
        couleur("0");
        return;
    }
    Vehicule* tampon;
    tampon = vehicule;
    int compteur = 1;
    while(tampon != NULL){
        couleur("1");//EN GRAS
        printf("\n");
        if(tampon->but == -1 || tampon->but == 0){                            //Si le vehicule n'a pas de purpose renseigne
            printf("Vehicule n°%d : type de trajet non renseigne\n", compteur);
        }
        else if(tampon->but == 1){                                            //Si le vehicule fait du DOMICILE-TRAVAIL
            printf("Vehicule n°%d : Domicile - Travail\n", compteur);
        }
        else if(tampon->but == 2){                                            //Si le vehicule fait du DOMICILE-ECOLE
            printf("Vehicule n°%d : Domicile - Ecole\n", compteur);
        }
        else if(tampon->but == 3){                                            //Si le vehicule va faire des courses
            printf("Vehicule n°%d : Courses\n", compteur);
        }
        else if(tampon->but == 4){                                            //Si le vehicule fait un deplacement pro
            printf("Vehicule n°%d : Deplacement professionnel\n", compteur);
        }
        else if(tampon->but == 5){                                            //Si le vehicule va en LOISIR
            printf("Vehicule n°%d : Loisirs\n", compteur);
        }
        else if(tampon->but >= 6){                                            //Si le vehicule fait autre chose
            printf("Vehicule n°%d : Autre\n", compteur);
        }
        couleur("0");//NORMAL
        afficher_victimes(tampon->victime);              //On affiche toutes les victimes de ce vehicule
        
        tampon = tampon->suivant;                        //On passe au vehicule suivant
        compteur++;
    }
}

void afficher_victimes(Victime* victime){ //On affiche toutes les victimes du vehicule
    if(victime == NULL){
        printf("\tPas de victime dans le vehicule (probleme !)\n");
    }
    Victime* tampon;
    tampon = victime;
    int compteur = 1;

    while(tampon != NULL){        
        if(tampon->severite == 1){
            if(tampon->genre == 1){
                printf("\tVictime n°%d, Homme de %d ans, ", compteur,tampon->age);
                couleur("32"); //VERT
                printf(" indemne\n");
                couleur("0");
            }
            else if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("32"); //VERT
                printf(" indemne\n");
                couleur("0");
            }
            else{
                printf("\tVictime n°%d, genre non renseigne, ", compteur);
                couleur("32"); //VERT
                printf(" indemne\n");
                couleur("0");
            }
        }
        else if(tampon->severite == 2){
            if(tampon->genre == 1){
                printf("\tVictime n°%d, Homme de %d ans, ", compteur,tampon->age);
                couleur("31"); //ROUGE
                printf(" mort\n");
                couleur("0");
            }
            else if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("31"); //ROUGE
                printf(" morte\n");
                couleur("0");
            }
            else{
                printf("\tVictime n°%d, genre non renseigne, ",compteur);
                couleur("31"); //ROUGE
                printf(" morte\n");
                couleur("0");
            }
        }
        else if(tampon->severite == 3){
            if(tampon->genre == 1){
                printf("\tVictime n°%d, Homme de %d ans, ", compteur,tampon->age);
                couleur("35"); //MAGENTA
                printf(" gravement blesse\n");
                couleur("0");
            }
            else if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("35"); //MAGENTA
                printf(" gravement blessee\n");
                couleur("0");
            }
            else{
                printf("\tVictime n°%d, genre non renseigne, ", compteur);
                couleur("35"); //MAGENTA
                printf(" gravement blesse\n");
                couleur("0");
            }
        }
        else if(tampon->severite == 4){
            if(tampon->genre == 1){
                printf("\tVictime n°%d, Homme de %d ans, ", compteur,tampon->age);
                couleur("33"); //JAUNE
                printf(" legerement blesse\n");
                couleur("0");
            }
            else if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("33"); //JAUNE
                printf(" legerement blessee\n");
                couleur("0");
            }
            else{
                printf("\tVictime n°%d, genre non renseigne, ", compteur);
                couleur("33"); //JAUNE
                printf(" legerement blesse\n");
                couleur("0");
            }
        }
        tampon = tampon->suivant;
        compteur ++;
    }
    
}




void affichage_donnees_avl(Accident* a, long cle){ //Fonction principale pour afficher les vehicules avec leurs victimes
    Accident* tampon;
    tampon = rechercher_accident(a, cle);
    if(tampon == NULL){
        return;
    }
    printf("______________________________________________________________________\n");
    couleur("1");//EN GRAS
    printf("\nAccident : %ld\n\n", tampon->cle);
    couleur("0");
    printf("______________________________________________________________________\n");
    afficher_vehicule(tampon->vehicule);
}
