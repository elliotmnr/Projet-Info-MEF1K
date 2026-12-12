#include "age_data.h"
#include "commun.h"

Chainon* ajouter_age(Chainon* liste, int age){ //Fonction qui ajoute dans une liste chainee un nouveau chainon age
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
    nouveau->age = age; // On initialise tout les compteurs à zero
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

int existe(Chainon* liste, int age){ //Fonction qui renvoit 1 si chainon age present, 0 sinon
    Chainon* temp = liste;
    while(temp != NULL && temp->age < age){
        temp = temp->suivant;
    }
    if(temp != NULL && temp->age == age){
        return 1;
    }
    return 0;
}

void mettre_a_jour(Chainon* liste, int choix_genre, int choix_usager, int age){ //Fonction qui mets à jour le chainon selectionner. Elle va lui ajouter au compteur les genres et les types selectionnées
    Chainon* temp = liste;
    while(temp != NULL && temp->age < age){
        temp = temp->suivant;
    }
    if(temp == NULL || temp->age != age){
        printf("Age introuvable dans AGE_DATA\n");
        exit(6);
    }
    if(choix_genre == 1){
        if(choix_usager == 1){
            temp->homme_conducteur++;
        }
        else if(choix_usager == 2){
            temp->homme_passager++;
        }
        else if(choix_usager == 3){
            temp->homme_pieton++;
        }
    }
    else if(choix_genre == 2){
        if(choix_usager == 1){
            temp->femme_conducteur++;
        }
        else if(choix_usager == 2){
            temp->femme_passager++;
        }
        else if(choix_usager == 3){
            temp->femme_pieton++;
        }
    }
}

Chainon* remplir_liste(FILE* fichier, Chainon* liste){ //Fonction qui lit le fichier et qui remplit et construit la liste chainee avec les ages
    int c;
    Ligne_age ligne;
    while((c = fgetc(fichier)) != '\n' && c != EOF){
    }
    while(fscanf(fichier,"%d;%*d;%*[^;];%*d;%d;%*d;%d;%d;%*d", &ligne.annee, &ligne.user_type, &ligne.gender, &ligne.birth) == 4){ //Lit chaque ligne
        int age = ligne.annee - ligne.birth;   
        if(ligne.birth > 0 && age >= 0 && (ligne.gender == 1 || ligne.gender == 2) && ligne.user_type >= 1 && ligne.user_type <= 3){ //On ne garde que les lignes qui correspondent bien
            if(existe(liste, age) == 0){
                liste = ajouter_age(liste, age);
            }
            mettre_a_jour(liste, ligne.gender, ligne.user_type, age);
        }
    }
    return liste;
}

void calculer_effectifs(Chainon* temp, int choix_genre, int choix_usager, int* nb_homme, int* nb_femme){ //Focntion qui permet de compter leffectif qui nous interesse dans la liste chainees
    *nb_homme = 0;
    *nb_femme = 0;
    if(choix_genre == 1 || choix_genre == 3){
        if(choix_usager == 1 || choix_usager == 4){
            *nb_homme += temp->homme_conducteur;
        }
        if(choix_usager == 2 || choix_usager == 4){
            *nb_homme += temp->homme_pieton;
        }
        if(choix_usager == 3 || choix_usager == 4){
            *nb_homme += temp->homme_passager;
        }
    }
    if(choix_genre == 2 || choix_genre == 3){
        if(choix_usager == 1 || choix_usager == 4){
            *nb_femme += temp->femme_conducteur;
        }
        if(choix_usager == 2 || choix_usager == 4){
            *nb_femme += temp->femme_pieton;
        }
        if(choix_usager == 3 || choix_usager == 4){
            *nb_femme += temp->femme_passager;
        }
    }
}

void afficher_age_tranche(int debut, int fin){ //Fonction qui permet de faire dans les graphiques ca : || 10 - 15 || par exemple
    if(debut==fin){
        printf("|| %3d     ||",debut);
    }else{
        printf("|| %3d-%3d ||",debut,fin);
    }
}

void init_graphique(int choix_usager, int choix_precision){ //C'est toute la présentation et de la légende du graphique de la pyramide des ages
    couleur("1");
    printf("\n========== PYRAMIDE DES AGES ==========\n");
    printf("Repartition des personnes impliquees dans les accidents\n");
    if(choix_usager == 1){
        printf("Usagers : Conducteurs\n");
    }
    else if(choix_usager == 2){
        printf("Usagers : Pietons\n");
    }
    else if(choix_usager == 3){
        printf("Usagers : Passagers\n");
    }
    else{
        printf("Usagers : Tous les usagers\n");
    }
    if(choix_precision == 1){
        printf("Precision : Age par age\n");
        printf("Echelle : 1 %% = 10 blocs\n");
    }
    else if(choix_precision == 2){
        printf("Precision : Tranches de 5 ans\n");
        printf("Echelle : 1 %% = 4 blocs\n");
    }
    else if(choix_precision == 3){
        printf("Precision : Tranches de 10 ans\n");
        printf("Echelle : 1 %% = 2 blocs\n");
    }
    couleur("0");
    printf("%59s    %-6s  %-11s", "Hommes (%)", "AGE", "Femmes (%)\n");
}

void affichage_pyramide_ages(int debut, int fin, int nb_homme, int nb_femme, int total, int choix_precision){ //Permet de faire le graphique en pyramide des ages
    if(total == 0){
        return;
    }
    int largeur = 50;
    int coefficient = 10;
    if(choix_precision == 2){
        coefficient = 4;
    }
    else if(choix_precision == 3){
        coefficient = 2;
    }
    float pourcentage_homme = 100.0 * nb_homme / total;
    float pourcentage_femme = 100.0 * nb_femme / total;
    int nb_blocs_homme = round(pourcentage_homme * coefficient);
    int nb_blocs_femme = round(pourcentage_femme * coefficient);
    couleur("1");
    printf("%6.2f %% ", pourcentage_homme);
    couleur("0");
    for(int i = 0; i < largeur - nb_blocs_homme; i++){
        printf(" ");
    }
    couleur("34");
    for(int i = 0; i < nb_blocs_homme; i++){
        printf("█");
    }
    couleur("0");
    afficher_age_tranche(debut, fin);
    couleur("35");
    for(int i = 0; i < nb_blocs_femme; i++){
        printf("█");
    }
    couleur("0");
    for(int i = 0; i < largeur - nb_blocs_femme; i++){
        printf(" ");
    }
    couleur("1");
    printf(" %6.2f %%\n", pourcentage_femme);
    couleur("0");
}

void init_graphique_simple(int choix_genre, int choix_usager){ //C'est toute la présentation et de la légende du graphique simple
    couleur("1");
    printf("\n========== REPARTITION PAR AGE ==========\n");
    printf("Repartition des personnes impliquees dans les accidents\n");
    if(choix_genre == 1){
        printf("Genre : Hommes\n");
    }
    else if(choix_genre == 2){
        printf("Genre : Femmes\n");
    }
    else{
        printf("Genre : Hommes et Femmes\n");
    }
    if(choix_usager == 1){
        printf("Usagers : Conducteurs\n");
    }
    else if(choix_usager == 2){
        printf("Usagers : Pietons\n");
    }
    else if(choix_usager == 3){
        printf("Usagers : Passagers\n");
    }
    else{
        printf("Usagers : Tous les usagers\n");
    }
    printf("Echelle : 1 %% = 2 blocs\n\n");
    couleur("0");
    printf("%8s\n","AGE");
}

void affichage_graphique_simple(int debut, int fin, int total, int nb_type_selec){ //Permet de faire le graphique simple
    if(total == 0){
        return;
    }
    int largeur = 50;
    int coefficient = 2;
    float pourcentage = 100.0 * nb_type_selec / total;
    int nb_blocs = round(pourcentage * coefficient);
    afficher_age_tranche(debut, fin);
    couleur("32");
    for(int i = 0; i < nb_blocs; i++){
        printf("█");
    }
    couleur("0");
    for(int i = 0; i < largeur - nb_blocs; i++){
        printf(" ");
    }
    couleur("1");
    printf(" %6.2f %%\n", pourcentage);
    couleur("0");
}


void init_graphique_usagers(int choix_genre, int choix_precision){ //C'est toute la présentation et de la légende du graphique des usagers
    couleur("1");
    printf("\n========== REPARTITION PAR TYPE D'USAGER ==========\n");
    printf("Repartition des personnes impliquees dans les accidents\n");
    if(choix_genre == 1){
        printf("Genre : Hommes\n");
    }
    else if(choix_genre == 2){
        printf("Genre : Femmes\n");
    }
    else{
        printf("Genre : Hommes et Femmes\n");
    }
    if(choix_precision == 1){
        printf("Precision : Age par age\n");
        printf("Echelle : 1 %% = 5 blocs\n");
    }
    else if(choix_precision == 2){
        printf("Precision : Tranches de 5 ans\n");
        printf("Echelle : 1 %% = 2 blocs\n");
    }
    else if(choix_precision == 3){
        printf("Precision : Tranches de 10 ans\n");
        printf("Echelle : 1 %% = 1 bloc\n");
    }
    couleur("0");
    printf("\nLegende :\n");
    couleur("44");
    printf("Conducteurs ");
    couleur("46");
    printf(" Passagers ");
    couleur("45");
    printf(" Pietons ");
    couleur("0");
    printf("\n\n");
    printf("%8s\n","AGE");
}

void affichage_graphique_usagers(int debut, int fin, int total, int nb_conducteurs, int nb_passagers, int nb_pietons, int choix_precision){
    if(total <= 0){
        return;
    }
    int largeur = 50;
    int coefficient = 5;
    if(choix_precision == 2){
        coefficient = 2;
    }
    else if(choix_precision == 3){
        coefficient = 1;
    }
    float pourcentage_conducteurs = 100.0 * nb_conducteurs / total;
    float pourcentage_passagers = 100.0 * nb_passagers / total;
    float pourcentage_pietons = 100.0 * nb_pietons / total;
    float pourcentage_total = 100.0 * (nb_conducteurs + nb_passagers + nb_pietons) / total;
    int nb_blocs_conducteurs = round(pourcentage_conducteurs * coefficient);
    int nb_blocs_passagers = round(pourcentage_passagers * coefficient);
    int nb_blocs_pietons = round(pourcentage_pietons * coefficient);
    int nb_blocs_total = nb_blocs_conducteurs + nb_blocs_passagers + nb_blocs_pietons;
    afficher_age_tranche(debut, fin);
    couleur("34");
    for(int i = 0; i < nb_blocs_conducteurs; i++){
        printf("█");
    }
    couleur("36");
    for(int i = 0; i < nb_blocs_passagers; i++){
        printf("█");
    }
    couleur("35");
    for(int i = 0; i < nb_blocs_pietons; i++){
        printf("█");
    }
    couleur("0");
    for(int i = 0; i < largeur - nb_blocs_total; i++){
        printf(" ");
    }
    couleur("1");
    printf(" %6.2f %%\n", pourcentage_total);
    couleur("0");
}

void afficher_age_data(Chainon* liste, int choix_genre, int choix_usager, int choix_graphique, int choix_precision){ // Calcule les effectifs, regroupe les ages par tranches et affiche le graphique selectionne.
    Chainon* temp = liste;
    int total = 0;
    int nb_homme, nb_femme;
    int taille_tranche = 1;
    if(choix_precision == 2){
        taille_tranche = 5;
    }
    else if(choix_precision == 3){
        taille_tranche = 10;
    }
    while(temp != NULL){
        calculer_effectifs(temp, choix_genre, choix_usager, &nb_homme, &nb_femme);
        total += nb_homme + nb_femme;
        temp = temp->suivant;
    }
    if(total == 0){
        printf("Aucune donnee disponible.\n");
        return;
    }
    if(choix_graphique == 1){
        init_graphique_simple(choix_genre, choix_usager);
    }
    else if(choix_graphique == 2){
        init_graphique(choix_usager, choix_precision);
    }
    else if(choix_graphique == 3){
        init_graphique_usagers(choix_genre, choix_precision);
    }
    temp = liste;
    while(temp != NULL){
        int debut, fin;
        if(temp->age == 0){
            debut = 0;
            fin = 0;
        }
        else{
            debut = temp->age - (temp->age - 1) % taille_tranche;
            fin = debut + taille_tranche - 1;
        }
        int total_homme = 0; //effectifs de la tranche entiere
        int total_femme = 0;
        int total_conducteurs = 0;
        int total_passagers = 0;
        int total_pietons = 0;
        while(temp != NULL && temp->age <= fin){
            if(choix_graphique == 1 || choix_graphique == 2){
                calculer_effectifs(temp, choix_genre, choix_usager, &nb_homme, &nb_femme);
                total_homme += nb_homme;
                total_femme += nb_femme;
            }
            else if(choix_graphique == 3){
                calculer_effectifs(temp, choix_genre, 1, &nb_homme, &nb_femme);
                total_conducteurs += nb_homme + nb_femme;
                calculer_effectifs(temp, choix_genre, 2, &nb_homme, &nb_femme);
                total_pietons += nb_homme + nb_femme;
                calculer_effectifs(temp, choix_genre, 3, &nb_homme, &nb_femme);
                total_passagers += nb_homme + nb_femme;
            }
            temp = temp->suivant;
        }
        if(choix_graphique == 1){
            affichage_graphique_simple(debut, fin, total, total_homme + total_femme);
        }
        else if(choix_graphique == 2){
            affichage_pyramide_ages(debut, fin, total_homme, total_femme, total, choix_precision);
        }
        else if(choix_graphique == 3){
            affichage_graphique_usagers(debut, fin, total, total_conducteurs, total_passagers, total_pietons,choix_precision);
        }
    }
    couleur("33");
    printf("\nTotal : %d personnes", total);
    couleur("0");
    printf("\n\n");
}

void menu_age_data(Chainon* liste){ //Fonction d'affichage du menu interface utilisateur
    int choix_genre;
    int choix_usager;
    int choix_precision;
    int choix_graphique;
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
        vide_buffer();
        if(verif != 1 || choix_genre < 0 || choix_genre > 3){
            couleur("31");
            printf("Choix du genre invalide, veuillez selectionner a nouveau\n");
            couleur("0");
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
        vide_buffer();
        if(verif != 1 || choix_usager < 1 || choix_usager > 4){
            couleur("31");
            printf("Choix du type d'usagers invalide, veuillez selectionner a nouveau\n");
            couleur("0");
        }
    }while(verif != 1 || choix_usager < 1 || choix_usager > 4);
    do{
        printf("Veuillez selectionner le type de graphique :\n");
        printf("1 - Repartition simple par age\n");
        if(choix_genre == 3){
            printf("2 - Pyramides des ages\n");
        }
        if(choix_usager == 4){
            printf("3 - Comparaison des types d'usagers\n");
        }
        printf("\nVotre choix : ");
        verif= scanf("%d",&choix_graphique);
        if(verif == EOF){
            return;
        }
        vide_buffer();
        if(verif != 1 || choix_graphique < 1 || choix_graphique > 3 || (choix_graphique==2 && choix_genre != 3) || (choix_graphique == 3 && choix_usager != 4)){
            couleur("31");
            printf("Choix du type de graphique invalide, veuillez selectionner a nouveau\n");
            couleur("0");
        }
    }while(verif != 1 || choix_graphique < 1 || choix_graphique > 3 || (choix_graphique==2 && choix_genre != 3) || (choix_graphique == 3 && choix_usager != 4));
    do{
        printf("Veuillez selectionner la precision :\n");
        printf("1 - Age par age\n");
        printf("2 - Tranches de 5 ans\n");
        printf("3 - Tranches de 10 ans\n\n");
        printf("Votre choix : ");
        verif= scanf("%d",&choix_precision);
        if(verif == EOF){
            return;
        }
        vide_buffer();
        if(verif != 1 || choix_precision < 1 || choix_precision > 3){
            couleur("31");
            printf("Choix de la precision invalide, veuillez selectionner a nouveau\n");
            couleur("0");
        }
    }while(verif != 1 || choix_precision < 1 || choix_precision > 3);
    afficher_age_data(liste, choix_genre, choix_usager, choix_graphique, choix_precision);
}


void liberer_liste(Chainon* liste){ //Libere toute la chainee
    Chainon* temp;
    while(liste != NULL){
        temp = liste;
        liste = liste->suivant;
        free(temp);
    }
}
