#include "commun.h"

void vide_buffer(){ // vide buffer pour tous les choix en scanf
    while((getchar())!='\n'){
    }
}

void vide_buffer_EOF(){ //le vide_buffer de lecture de fichier pour fscanf/fgets
    int c;
    while((c = getchar())!='\n' && c != EOF){
    }
}
