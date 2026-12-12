#include "commun.h"


void vide_buffer(){ //le vide_buffer de lecture de fichier pour fscanf/fgets
    int c;
    while((c = getchar())!='\n' && c != EOF){
    }
}
