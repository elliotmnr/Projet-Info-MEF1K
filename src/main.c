#include "annee_data.h"
#include "age_data.h"
#include "crash_data.h"
#include "commun.h"



int main(int argc, char *argv[]){
    if(argc != 3){
        couleur("31"); //ROUGE
        printf("Utilisation : %s <mode> <fichier>\n", argv[0]);
        couleur("0"); //NORMAL
        return 1;
    }
    FILE* fichier = NULL;
    fichier = fopen(argv[2], "r");
    if(fichier == NULL){
        couleur("31"); //ROUGE
        printf("Erreur d'ouverture du fichier\n");
        couleur("0");  //NORMAL
        return 1;
    }


    // MODE YEAR DATA
    if(strcmp(argv[1], "YEAR_DATA") == 0){
        int annee;
        int continuer = 1;
        int verif = 0;
        Annee tab[20];
        initialisation_tab(tab); //Creation du tableau de 20 cases
        remplir_tableau(fichier, tab); //Lecture du fichier et insertion de chaque annee dans le tableau
        while(continuer == 1){
            annee = choix_annee();
            afficher_stats(tab, annee); //Affichage des statistiques de l'annee choisie et possiblement des extremums
            do{
                printf("\nVoulez-vous observer une autre annee ?\n1 : Oui\n0 : Non\n");
                verif = scanf("%d", &continuer);
                if(verif == EOF){
                    continuer = 0;
                    break;
                }
                vide_buffer();
                if(verif != 1 || (continuer !=1 && continuer != 0)){
                    couleur("31");//ROUGE
                    printf("Choix invalide !\n");
                    couleur("0"); //NORMAL
                    continuer = -1;
                }
            }while(continuer != 0 && continuer != 1);
            
        }
    }

    // MODE AGE DATA
    else if(strcmp(argv[1], "AGE_DATA") == 0){ 
        int continuer = 1;
        Chainon* liste = NULL;
        liste = remplir_liste(fichier, liste);
        int verif;
        while(continuer == 1){
            menu_age_data(liste);
            do{
                couleur("1");
                printf("Voulez-vous observer un autre graphique ?\n");
                couleur("0");
                printf("1 : Oui\n0 : Non\n");
                verif = scanf("%d",&continuer);
                if(verif == EOF){
                    continuer = 0;
                    break;
                }
                vide_buffer();
                if(verif!=1 || (continuer > 1 || continuer < 0)){
                    couleur("31");
                    printf("Choix invalide, veuillez selectionner à nouveau\n");
                    couleur("0");
                }
            }while(verif!=1 || (continuer > 1 || continuer < 0));
        }
            liberer_liste(liste);
    }

    //MODE CRASH DATA
    else if(strcmp(argv[1], "CRASH_DATA") == 0){
        
        long cle;
        short annee;
        int id_collision;
        int verif = 0;
        int continuer = 1;
        
        Accident* a = NULL;
        a = remplir_AVL(a, fichier); //Fonction principale qui cree l'AVL en l'equilibrant
        if(a == NULL){
            printf("Aucun accident dans le fichier :(\n");
        }
        else{
            while(continuer == 1){
                
                annee = choix_annee(); //Utilisation d'une fonction de annee_data.c
                id_collision = choix_collision();

                cle = (((long)annee)*100000000) + ((long)id_collision);
                affichage_donnees_avl(a, cle); //Parcours de l'AVL et selection des bonnes informations
                do{
                    printf("\nVoulez-vous observer un autre accident ?\n1 : Oui\n0 : Non\n");
                    verif = scanf("%d", &continuer);
                    if(verif == EOF){
                        continuer = 0;
                        break;
                    }
                    vide_buffer();
                    if(verif != 1 || (continuer !=1 && continuer != 0)){
                        couleur("31"); //ROUGE
                        printf("Choix invalide !\n");
                        couleur("0"); //NORMAL
                        continuer = -1;
                    }
                }while(continuer != 0 && continuer != 1);

            }
            liberer_AVL(a); //On free toutes les instances de l'AVL (victimes puis vehicules puis accidents)
        }
    }

    // MODE INCONNU
    else {
        couleur("31"); //ROUGE
        printf("Mode inconnu : %s\n", argv[1]);
        couleur("0"); //NORMAL
    }

    fclose(fichier); //Fermeture du fichier
    return 0;
}
