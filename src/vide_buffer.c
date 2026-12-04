#include "vide_buffer.h"

void vide_buffer(){
    while((getchar())!='\n'){
    }
}

void vide_buffer_EOF(){
    int c;
    while((c = getchar())!='\n' && c != EOF){
    }
}
