#ifndef COMMUN
#define COMMUN
#include <stdio.h>
#define couleur(param) printf("\033[%sm",param) //Pour la couleur

void vide_buffer();
void vide_buffer_EOF();

#endif
