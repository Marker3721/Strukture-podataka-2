#ifndef ARTIKL_H
#define ARTIKL_H

typedef struct Artikl{
    char naziv[20];
    int kolicina;
    double cijena;
    struct Artikl* nextArt;
}Artikl;

int addArtikl(Artikl* head, char* naziv, int kolicina, double cijena);
int printArtikle(Artikl* head);
int freeArtikl(Artikl* head);

#endif