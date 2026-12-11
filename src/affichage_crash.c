#include "crash_data.h"
#include "vide_buffer.h"



int choix_collision(){
    int verif = 0;
    int id_collision = -1;
    char fin;
    do{
        printf("Quel numero de collision voulez-vous observer ?\n");
        verif = scanf("%d%c",&id_collision, &fin);
        if(verif != 2 || fin != '\n' || id_collision <= 0 || id_collision >= 2000000){
            if(verif == 0 || fin != '\n'){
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

Accident* rechercher_accident(Accident* a, long cle){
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


void afficher_vehicule(Vehicule* vehicule){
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
        if(tampon->but == -1 || tampon->but == 0){
            printf("Vehicule n°%d : type de trajet non renseigne\n", compteur);
        }
        else if(tampon->but == 1){
            printf("Vehicule n°%d : Domicile - Travail\n", compteur);
        }
        else if(tampon->but == 2){
            printf("Vehicule n°%d : Domicile - Ecole\n", compteur);
        }
        else if(tampon->but == 3){
            printf("Vehicule n°%d : Courses\n", compteur);
        }
        else if(tampon->but == 4){
            printf("Vehicule n°%d : Deplacement professionnel\n", compteur);
        }
        else if(tampon->but == 5){
            printf("Vehicule n°%d : Loisirs\n", compteur);
        }
        else if(tampon->but >= 6){
            printf("Vehicule n°%d : Autre\n", compteur);
        }
        couleur("0");
        afficher_victimes(tampon->victime);
        
        tampon = tampon->suivant;
        compteur++;
    }
}

void afficher_victimes(Victime* victime){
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
            if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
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
            if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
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
            if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("35"); //MAGENTA
                printf(" gravement blessee\n");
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
            if(tampon->genre == 2){
                printf("\tVictime n°%d, Femme de %d ans, ", compteur,tampon->age);
                couleur("33"); //JAUNE
                printf(" legerement blessee\n");
                couleur("0");
            }
        }
        tampon = tampon->suivant;
        compteur ++;
    }
    
}




void affichage_donnees_avl(Accident* a, long cle){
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
