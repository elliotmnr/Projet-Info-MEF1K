#include "age_data.h"


Chainon* ajouter_age(Chainon* liste, int age){
    Chainon* temp = liste;
    Chainon* precedent = NULL;
    while(temp != NULL && temp->age < age){
        precedent = temp;
        temp = temp->suivant;
    }
    if(temp != NULL && temp->age == age){
        return liste;
    }
    Chainon* nouveau = malloc(sizeof(Chainon));
    if(nouveau == NULL){
        printf("Erreur allocation Chainon AGE_DATA\n");
        exit(4);
    }
    nouveau->age = age;
    nouveau->homme_conducteur = 0;
    nouveau->homme_passager = 0;
    nouveau->homme_pieton = 0;
    nouveau->femme_conducteur = 0;
    nouveau->femme_passager = 0;
    nouveau->femme_pieton = 0;
    nouveau->suivant = temp;
    if(precedent == NULL){
        return nouveau;
    }
    precedent->suivant = nouveau;
    return liste;
}

void vide_buffer1(){
    int c;
    while((c = getchar()) != '\n' && c != EOF){
    }
}

int existe(Chainon* liste, int age){
    Chainon* temp = liste;
    while(temp != NULL && temp->age < age){
        temp = temp->suivant;
    }
    if(temp != NULL && temp->age == age){
        return 1;
    }
    return 0;
}

void mettre_a_jour(Chainon* liste, int gender, int user_type, int age){
    Chainon* temp = liste;
    while(temp != NULL && temp->age < age){
        temp = temp->suivant;
    }
    if(temp == NULL || temp->age != age){
        printf("Age introuvable dans AGE_DATA\n");
        exit(6);
    }
    if(gender == 1){
        if(user_type == 1){
            temp->homme_conducteur++;
        }
        else if(user_type == 2){
            temp->homme_passager++;
        }
        else if(user_type == 3){
            temp->homme_pieton++;
        }
    }
    else if(gender == 2){
        if(user_type == 1){
            temp->femme_conducteur++;
        }
        else if(user_type == 2){
            temp->femme_passager++;
        }
        else if(user_type == 3){
            temp->femme_pieton++;
        }
    }
}

Chainon* remplir_liste(FILE* fichier, Chainon* liste){
    int c;
    Ligne_age ligne;
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }
    while(fscanf(fichier,"%d;%*d;%*d;%*d;%d;%*d;%d;%d;%*d", &ligne.annee, &ligne.user_type, &ligne.gender, &ligne.birth) == 4){
        int age = ligne.annee - ligne.birth;   
        if(ligne.birth > 0 && age >= 0 && (ligne.gender == 1 || ligne.gender == 2) && ligne.user_type >= 1 && ligne.user_type <= 3){
            if(existe(liste, age) == 0){
                liste = ajouter_age(liste, age);
            }
            mettre_a_jour(liste, ligne.gender, ligne.user_type, age);
        }
    }
    return liste;
}

void calculer_effectifs(Chainon* temp, int genre, int usagers, int* nb_homme, int* nb_femme){
    *nb_homme = 0;
    *nb_femme = 0;
    if(genre == 1 || genre == 3){
        if(usagers == 1 || usagers == 4){
            *nb_homme += temp->homme_conducteur;
        }
        if(usagers == 2 || usagers == 4){
            *nb_homme += temp->homme_pieton;
        }
        if(usagers == 3 || usagers == 4){
            *nb_homme += temp->homme_passager;
        }
    }
    if(genre == 2 || genre == 3){
        if(usagers == 1 || usagers == 4){
            *nb_femme += temp->femme_conducteur;
        }
        if(usagers == 2 || usagers == 4){
            *nb_femme += temp->femme_pieton;
        }
        if(usagers == 3 || usagers == 4){
            *nb_femme += temp->femme_passager;
        }
    }
}

void init_graphique(){
    printf("\n========== PYRAMIDE DES AGES ==========\n\n");
    printf( "   HOMMES       || AGE ||       FEMMES\n");
}

/*void affichage_en_graphique(int age, int nb_homme, int nb_femme, int total, int maximum){
    if(total <= 0 || maximum <= 0){
        return;
    }
    int largeur = 30;
    int nb_blocs_homme = round(30.0 * nb_homme / maximum);
    int nb_blocs_femme = round(30.0 * nb_femme / maximum);
    float pourcentage_homme = 100.0 * nb_homme / total;
    float pourcentage_femme = 100.0 * nb_femme / total;
    int nb_espace_homme = largeur - nb_blocs_homme;
    int nb_espace_femme = largeur - nb_blocs_femme;
    printf("%.2f %%", pourcentage_homme);
    for(int i = 0; i < nb_espace_homme; i++){
        printf(" ");
    }
    for(int i = 0; i < nb_blocs_homme; i++){
        printf("█");
    }
    printf(" || %3d || ", age);
    for(int i = 0; i < nb_blocs_femme; i++){
        printf("█");
    }
    for(int i = 0; i < nb_espace_femme; i++){
        printf(" ");
    }
    printf(" %.2f %%\n", pourcentage_femme);
}
*/

void affichage_graphique_barre(int age, int total, int nb_type_selec){
    if(total == 0){
        return;
    }
    float pourcentage = 100.0 * nb_type_selec / total;
    int nb_blocs = round(pourcentage * 2);
    printf("|| %3d || ", age);
    for(int i = 0; i < nb_blocs; i++){
        printf("█");
    }
    printf(" %.2f %%\n", pourcentage);
}

void fin_graphique_barre(){
    printf("          ");
    for(int i = 0; i <= 30; i += 5){
        printf("%-10d", i);
    }
    printf("\n");
}

void afficher_age_data(Chainon* liste, int genre, int usagers){
    Chainon* temp = liste;
    int total = 0;
    int nb_homme, nb_femme;
    while(temp != NULL){
        calculer_effectifs(temp, genre, usagers, &nb_homme, &nb_femme);
        total += nb_homme + nb_femme;
        temp = temp->suivant;
    }
    if(total == 0){
        printf("Aucune donnee disponible.\n");
        return;
    }
    temp = liste;
    printf("\n========== STATISTIQUES PAR AGE ==========\n");
    while(temp != NULL){
        calculer_effectifs(temp, genre, usagers, &nb_homme, &nb_femme);
        affichage_graphique_barre(temp->age, total, nb_homme + nb_femme);
        temp = temp->suivant;
    }
    fin_graphique_barre();
    printf("\nTotal : %d personnes\n", total);
}

void menu_age_data(Chainon* liste){
    int choix_genre;
    int choix_usager;
    int verif;
    do{
        printf("\n========== MODE AGE_DATA ==========\n");
        printf("\nVeuillez selectionner le genre\n");
        printf("1 - Hommes\n");
        printf("2 - Femmes\n");
        printf("3 - Hommes & Femmes\n");
        printf("0 - Quitter\n\n");
        printf("Votre choix : ");
        verif = scanf("%d", &choix_genre);
        if(verif == EOF){
            return;
        }
        vide_buffer1();
        if(verif != 1 || choix_genre < 0 || choix_genre > 3){
            printf("Choix du genre invalide, veuillez selectionner a nouveau\n");
        }
    }while(verif != 1 || choix_genre < 0 || choix_genre > 3);
    if(choix_genre == 0){
        return;
    }
    do{
        printf("\nVeuillez selectionner le type d'usagers\n");
        printf("1 - Conducteurs\n");
        printf("2 - Pietons\n");
        printf("3 - Passagers\n");
        printf("4 - Conducteurs & Pietons & Passagers\n\n");
        printf("Votre choix : ");
        verif = scanf("%d", &choix_usager);
        if(verif == EOF){
            return;
        }
        vide_buffer1();
        if(verif != 1 || choix_usager < 1 || choix_usager > 4){
            printf("Choix du type d'usagers invalide, veuillez selectionner a nouveau\n");
        }
    }while(verif != 1 || choix_usager < 1 || choix_usager > 4);
    afficher_age_data(liste, choix_genre, choix_usager);
}


void liberer_liste(Chainon* liste){
    Chainon* temp;
    while(liste != NULL){
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}