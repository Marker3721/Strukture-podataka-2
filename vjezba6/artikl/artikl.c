#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "artikl.h"

 int addArtikl(Artikl* head, char* naziv, int kolicina, double cijena){
    Artikl* newArtikl = (Artikl*)malloc(sizeof(Artikl));
    if (newArtikl == NULL){
        printf("Greška pri stvaranju novog artikla\n");
        return 1;
    }
    
    strncpy(newArtikl->naziv, naziv, sizeof(newArtikl->naziv));
    newArtikl->kolicina = kolicina;
    newArtikl->cijena = cijena;
    

    Artikl* temp = head;
    while (temp->nextArt != NULL && strcmp(temp->nextArt->naziv, newArtikl->naziv) <= 0){ 
        temp = temp->nextArt;
    }
    newArtikl->nextArt = temp->nextArt;
    temp->nextArt = newArtikl;
    return 0;
 }

 int printArtikle(Artikl* head){
    Artikl* art = head->nextArt;
    while(art != NULL){
        printf(" %s %d %.2f\n", art->naziv, art->kolicina, art->cijena);
        art = art->nextArt;
    }
    return 0;
 }

 int freeArtikl(Artikl* head){ 
    Artikl* art = head->nextArt;
    while (art != NULL){
        Artikl* artNext = art->nextArt;
        free(art);
        art = artNext;
    }
    head->nextArt = NULL; /*da nema visecih pointera*/
    return 0;
 }