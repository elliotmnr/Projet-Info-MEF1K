#ifndef VIDE_BUFFER
#define VIDE_BUFFER
#include <stdio.h>
#define couleur(param) printf("\033[%sm",param) //Pour la couleur

void vide_buffer();
void vide_buffer_EOF();

#endif