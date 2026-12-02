#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../artikl/artikl.h"
#include "racun.h"

Racun* createRacun(char* datum){
    Racun* newRacun = (Racun*)malloc(sizeof(Racun));
    if (newRacun == NULL){
        printf("Greska kod stvaranja novog racuna\n");
        return NULL;
    }
    strncpy(newRacun->datum, datum, sizeof(newRacun->datum));

    newRacun->nextArt = (Artikl*)malloc(sizeof(Artikl));   /* head artikla */
    if (newRacun->nextArt == NULL){
        printf("Greska kod stvaranja heada artikala\n");
        free(newRacun);
        return NULL;
    }


    newRacun->nextArt->nextArt = NULL;
    newRacun->nextRac = NULL;

    return newRacun;
}

int addRacun(Racun* head, Racun* newRacun){
    if(newRacun == NULL){
        printf("Greska kod dodavanja racuna");
        return 1;
    }

    Racun* temp = head;
    while (temp->nextRac != NULL && strcmp(temp->nextRac->datum, newRacun->datum) <= 0){
        temp = temp->nextRac;
    }
    newRacun->nextRac = temp->nextRac;
    temp->nextRac = newRacun;

    return 0;
}

int printRacune(Racun* head){
    Racun* rac = head->nextRac;
    while(rac != NULL){
        printf("%s\n", rac->datum);
        printArtikle(rac->nextArt);
        rac = rac->nextRac;
    }
    return 0;
}

int freeRacune(Racun* head){
    Racun* rac = head->nextRac;
    while( rac != NULL){
        Racun* racNext = rac->nextRac;
        freeArtikl(rac->nextArt);
        free(rac->nextArt); /*brise head artikla*/
        free(rac);
        rac = racNext;
    }
    head->nextRac = NULL;
    return 0;
}

