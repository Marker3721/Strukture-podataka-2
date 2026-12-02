#ifndef RACUN_H
#define RACUN_H
#include "../artikl/artikl.h"

typedef struct Racun{
    char datum[20];
    Artikl* nextArt;
    struct Racun* nextRac;
}Racun;

Racun* createRacun(char* datRum);
int addRacun(Racun* head, Racun* newRacun);
int printRacune(Racun* head);
int freeRacune(Racun* head);

#endif