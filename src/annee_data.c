#include "annee_data.h"
#include "commun.h"

void initialisation_tab(Annee tab[20]){ //Fonction qui initilalise le tableau principale pour le focntionnement du programme
    for(int i=0; i<20 ; i++){
            tab[i].annee = i+2005;
            tab[i].total_accident = 0;
            tab[i].total_indemne = 0;
            tab[i].total_mort = 0;
            tab[i].total_blesse_grave = 0;
            tab[i].total_blesse_leger = 0;
            }
}


void remplir_tableau(FILE* fichier, Annee tab[20]){ //Fonction qui remplit un tableau avec le code
    int c;
    int indice;
    int max_id[20] = {0};
    int* deja_vu[20];
    Ligne ligne;
    if(fichier == NULL){
        printf("Erreur lors de l'ouverture du fichier.\n");
        exit(4);
    }
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }
    while(fscanf(fichier,"%d;%d;%*d;%*d;%*d;%d;%*d;%*d;%*d", &ligne.annee, &ligne.id_collision, &ligne.severite) == 3){
        if(ligne.annee >= 2005 && ligne.annee <= 2024){
            indice = ligne.annee - 2005;
            if(ligne.id_collision > max_id[indice]){
                max_id[indice] = ligne.id_collision;
            }
        }
    }
    for(int i = 0; i < 20; i++){
        deja_vu[i] = malloc((max_id[i] + 1) * sizeof(int));
        if(deja_vu[i] == NULL){
            printf("Erreur allocation\n");
            exit(5);
        }
        for(int j = 0; j <= max_id[i]; j++){
            deja_vu[i][j] = 0;
        }
    }
    rewind(fichier);
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }
    while(fscanf(fichier,"%d;%d;%*d;%*d;%*d;%d;%*d;%*d;%*d",
        &ligne.annee, &ligne.id_collision, &ligne.severite) == 3){
        if(ligne.annee < 2005 || ligne.annee > 2024){
            continue;
        }
        indice = ligne.annee - 2005;
        if(ligne.id_collision < 0 ||
           ligne.id_collision > max_id[indice]){
            printf("Identifiant invalide\n");
            exit(4);
        }
        if(deja_vu[indice][ligne.id_collision] == 0){
            tab[indice].total_accident++;
            deja_vu[indice][ligne.id_collision] = 1;
        }
        if(ligne.severite == 1){
            tab[indice].total_indemne++;
        }
        else if(ligne.severite == 2){
            tab[indice].total_mort++;
        }
        else if(ligne.severite == 3){
            tab[indice].total_blesse_grave++;
        }
        else if(ligne.severite == 4){
            tab[indice].total_blesse_leger++;
        }
    }
    for(int i = 0; i < 20; i++){
        free(deja_vu[i]);
    }
}


int choix_annee(){ //Menu user pour lui demande quelle annee il veut regarder
    int annee = 0;
    int verif;
    char fin ='\0';
    do {
        printf("\nChoisissez une annee (2005-2024) : ");
        verif = scanf("%d%c", &annee, &fin);
        if(verif == EOF){
            exit(0);
        }
        if(verif != 2 || fin != '\n' || annee < 2005 || annee > 2024){
            if(verif == 0 || fin != '\n'){
                vide_buffer();
            }
            couleur("31");//ROUGE
            printf("Annee invalide.\n");
            couleur("0");
        }
    } while(verif != 2 || fin!= '\n' || annee < 2005 || annee > 2024);
    printf("______________________________________________________________________\n\n");
    return annee;
}

void afficher_stats(Annee tab[20], int annee){ //Affichage
    int indice = annee - 2005;
    int accidents = tab[indice].total_accident;
    int indemnes = tab[indice].total_indemne;
    int morts = tab[indice].total_mort;
    int grave = tab[indice].total_blesse_grave;
    int leger = tab[indice].total_blesse_leger;
    couleur("1");//EN GRAS
    printf("En %d, Il y a eu :\n",annee);
    couleur("0");
    printf("- %d accidents \n- %d indemnes \n- %d tues \n- %d blesses graves \n- %d blesses leger\n ", accidents , indemnes, morts, grave , leger);
    printf("______________________________________________________________________\n\n");
    afficher_extremums(tab);
}



int min_annee(Annee tab[20], int res){ //Bonus min 
    int min;
    int annee_min = 0;
    if(res == 1){
        min = tab[0].total_accident;
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_accident < min){
                min = tab[i].total_accident;
                annee_min = i;
            }
        }
    }
    else if(res == 2){
        min = tab[0].total_mort;
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_mort < min){
                min = tab[i].total_mort;
                annee_min = i;
            }
        }
    }
    else if(res == 3){
        min = tab[0].total_indemne;
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_indemne < min){
                min = tab[i].total_indemne;
                annee_min = i;
            }
        }
    }
    else if(res == 4){
        min = tab[0].total_blesse_leger;
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_blesse_leger < min){
                min = tab[i].total_blesse_leger;
                annee_min = i;
            }
        }
    }
    else if(res == 5){
        min = tab[0].total_blesse_grave;
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_blesse_grave < min){
                min = tab[i].total_blesse_grave;
                annee_min = i;
            }
        }
    }
    return annee_min + 2005;
}


int max_annee(Annee tab[20], int res){ //Bonus max
    int max = 0;
    int annee_max = 0;
    if(res == 1){
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_accident > max){
                max = tab[i].total_accident;
                annee_max = i;
            }
        }
    }
    else if(res == 2){
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_mort > max){
                max = tab[i].total_mort;
                annee_max = i;
            }
        }
    }
    else if(res == 3){
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_indemne > max){
                max = tab[i].total_indemne;
                annee_max = i;
            }
        }
    }
    else if(res == 4){
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_blesse_leger > max){
                max = tab[i].total_blesse_leger;
                annee_max = i;
            }
        }
    }
    else if(res == 5){
        for(int i = 0; i<20 ; i++){
            if(tab[i].total_blesse_grave > max){
                max = tab[i].total_blesse_grave;
                annee_max = i;
            }
        }
    }
    return annee_max + 2005;
}

void afficher_extremums(Annee tab[20]){ //Affichage 
    int res;
    int verif;
    printf("Voulez-vous voir la pire et la meilleure annee ?\n");
    printf("1 : OUI\n2 : NON\n");
    do{
        verif = scanf("%d", &res);
        if(verif == EOF){
            exit(0);
        }
        vide_buffer();
        
        if(verif != 1 || (res < 1 || res > 2)){
            couleur("31");
            printf("Choix invalide !\n");
            couleur("0");
        }
    }while(verif != 1 || (res < 1 || res > 2));


    if(res == 1 ){
        couleur("1");
        printf("En fonction de :\n");
        couleur("0");
        printf("\t1 : de nombre d'accidents\n\t2 : de morts\n\t3 : d'indemnes\n\t4 : de legerement blesses\n\t5 : de gravement blesses\n ");
        
        do{
            verif = scanf("%d", &res);
            if(verif==EOF){
                return;
            }
            vide_buffer();

            if(verif != 1 || (res < 1 || res > 5)){
                couleur("31");
                printf("Choix invalide !");
                couleur("0");
            }
        }while(verif != 1 || (res < 1 || res > 5));
        

        if(res == 1){
            printf("L'annee avec le plus d'accidents est %d\n", max_annee(tab,1));
            printf("L'annee avec le moins d'accidents est %d\n", min_annee(tab,1));
        }
        else if(res == 2){
            printf("L'annee avec le plus de morts est %d\n", max_annee(tab,2));
            printf("L'annee avec le moins de morts est %d\n", min_annee(tab,2));
        }
        else if(res == 3){
            printf("L'annee avec le plus d'indemnes est %d\n", max_annee(tab,3));
            printf("L'annee avec le moins d'indemnes' est %d\n", min_annee(tab,3));
        }
        else if(res == 4){
            printf("L'annee avec le plus de legerement blesses est %d\n", max_annee(tab,4));
            printf("L'annee avec le moins de legerement blesses est %d\n", min_annee(tab,4));
        }
        else if(res == 5){
            printf("L'annee avec le plus de gravement blesses est %d\n", max_annee(tab,5));
            printf("L'annee avec le moins de gravement blesses est %d\n", min_annee(tab,5));
        }

    }
}

