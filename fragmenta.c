#include "fragmenta.h"
#include <string.h>
#include <stdlib.h>

char* clonar(char* str){
    char* copia = (char*)malloc(sizeof(char) * (strlen(str)+1));
    strcpy(copia,str);
    return copia;
}




char **fragmenta(char*cadena){
    char* copia = clonar(cadena);
    int numPal = 0;
    for(char* token = strtok(copia," "); token != NULL; token = strtok(NULL," "))
        numPal = numPal + 1;
    strcpy(copia,cadena);
    char** frags = (char**)malloc(sizeof(char*) * (numPal + 1));
    frags[numPal] = NULL;
    int i = 0;
    for(char* token = strtok(copia," ");token != NULL; token = strtok(NULL," ")){
        frags[i] = clonar(token);
        i = i + 1;
    }
    free(copia);
    return frags;
}
void borrarg(char **arg){
    for(int i = 0;(arg[i] == NULL);i = i + 1){
        free(arg[i]);
    }
    free (arg);
    arg = NULL;
}

