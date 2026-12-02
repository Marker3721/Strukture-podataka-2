#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../artikl/artikl.h"
#include "../racun/racun.h"

int readFile(Racun* head, char* fileName);
int readRacun(Racun* head, char* fileName);
int sumRacuna(Racun* head);
int averageRacuna(Racun* head);
int maxRacuna(Racun* head);

int main(){
    Racun head;
    head.nextRac = NULL;
    readFile(&head, "racuni.txt");
    printf("1: Kolicina i ukupna cijena proizvoda u razdoblju.\n2: Prosjecna cijena proizvoda u razdoblju.\n3: Najskuplji proizvod u razdoblju.\nUnesi broj: ");
    char buffer[20];
    fgets(buffer, sizeof(buffer), stdin);
    int n = atoi(buffer);
    switch(n){
        case 1:
            sumRacuna(&head);
            break;
        case 2:
            averageRacuna(&head);
            break;
        case 3:
            maxRacuna(&head);
            break;
        default:
            printf("Nepodrzan unos");
            break;
    }
    freeRacune(&head);
    return 0;
}

int readFile(Racun* head, char* fileName){
    FILE* f = fopen(fileName, "r");
    if (f == NULL){
        printf("Greska kod otvaranja datoteke %s\n", fileName);
        fclose(f);
        return 1;
    }
    char fileName2[20];
    while(fscanf(f, "%19s", fileName2) == 1){
        readRacun(head, fileName2);
    }
    fclose(f);
    return 0;
}

int readRacun(Racun* head, char* fileName){
    FILE* f = fopen(fileName, "r");
    if (f == NULL){
        printf("Greska kod otvaranja datoteke %s\n", fileName);
        fclose(f);
        return 1;
    }

    int g, m, d;
    if (fscanf(f, "%d %d %d", &g, &m, &d) != 3) {
        printf("Greska kod citanja datoteke %s\n", fileName);
        fclose(f);
        return 1;
    }
    char datum[20];
    sprintf(datum, "%04d %02d %02d", g, m, d);

    Racun* rac = createRacun(datum);
    if (rac == NULL){
        printf("Greska kod stvaranja racuna %s\n", datum);
        return 1;
    }
    char naziv[20];
    int kolicina;
    double cijena;
    while(fscanf(f, "%19s %d %lf", naziv, &kolicina, &cijena) == 3){
        addArtikl(rac->nextArt, naziv, kolicina, cijena);
    }
    addRacun(head, rac);

    fclose(f);
    return 0;
}

int sumRacuna(Racun* head){
    int sumKolicina = 0;
    double sumCijena = 0.0;
    char naziv[20];
    char datum1[20];
    char datum2[20];

    printf("Proizvod: ");
    fgets(naziv, sizeof(naziv), stdin);
    naziv[strcspn(naziv, "\r\n")] = '\0';/*mice \n sa kraja stringa*/

    printf("Prvi datum(YYYY MM DD): ");
    fgets(datum1, sizeof(datum1), stdin);
    datum1[strcspn(datum1, "\r\n")] = '\0';

    printf("Drugi datum(YYYY MM DD): ");
    fgets(datum2, sizeof(datum2), stdin);
    datum2[strcspn(datum2, "\r\n")] = '\0';

    Racun* rac = head->nextRac;
    while(rac != NULL){
        if (strcmp(rac->datum, datum1) >= 0 && strcmp(rac->datum, datum2) <= 0){
            Artikl* art = rac->nextArt->nextArt; /*priskace head*/
            while (art != NULL){
                 if (strcmp(art->naziv, naziv) == 0){
                    sumKolicina += art->kolicina;
                    sumCijena += art->kolicina * art->cijena;
                 }
                 art = art->nextArt;
            }
        }
        rac = rac->nextRac;
    }
    printf("Kolicina: %d\nUkupna cijena: %.2f\n", sumKolicina, sumCijena);
    return 0;
}

int averageRacuna(Racun* head){
    int sumKolicina = 0;
    double sumCijena = 0.0;
    char naziv[20];
    char datum1[20];
    char datum2[20];

    printf("Proizvod: ");
    fgets(naziv, sizeof(naziv), stdin);
    naziv[strcspn(naziv, "\r\n")] = '\0';/*mice \n sa kraja stringa*/

    printf("Prvi datum(YYYY MM DD): ");
    fgets(datum1, sizeof(datum1), stdin);
    datum1[strcspn(datum1, "\r\n")] = '\0';

    printf("Drugi datum(YYYY MM DD): ");
    fgets(datum2, sizeof(datum2), stdin);
    datum2[strcspn(datum2, "\r\n")] = '\0';

    Racun* rac = head->nextRac;
    while(rac != NULL){
        if (strcmp(rac->datum, datum1) >= 0 && strcmp(rac->datum, datum2) <= 0){
            Artikl* art = rac->nextArt->nextArt; /*priskace head*/
            while (art != NULL){
                 if (strcmp(art->naziv, naziv) == 0){
                    sumKolicina += 1;
                    sumCijena += art->cijena;
                 }
                 art = art->nextArt;
            }
        }
        rac = rac->nextRac;
    }

    if (sumKolicina != 0){
        printf("Prosjecna cijena: %.2f", sumCijena/sumKolicina);
    }
    else{
        printf("Proizvod nije pronaden");
    }
    
    return 0;
}

int maxRacuna(Racun* head){
    char maxArtikl[20] = "";
    double maxCijena = 0.0;
    char datum1[20];
    char datum2[20];

    printf("Prvi datum(YYYY MM DD): ");
    fgets(datum1, sizeof(datum1), stdin);
    datum1[strcspn(datum1, "\r\n")] = '\0';

    printf("Drugi datum(YYYY MM DD): ");
    fgets(datum2, sizeof(datum2), stdin);
    datum2[strcspn(datum2, "\r\n")] = '\0';
    Racun* rac = head->nextRac;
    while(rac != NULL){
        if (strcmp(rac->datum, datum1) >= 0 && strcmp(rac->datum, datum2) <= 0){
            Artikl* art = rac->nextArt->nextArt; /*priskace head*/
            while (art != NULL){
                if(art->cijena > maxCijena){
                    maxCijena = art->cijena;
                    strncpy(maxArtikl, art->naziv, sizeof(maxArtikl));
                }
            art = art->nextArt;
            }
        }
    rac = rac->nextRac;
    }
    printf("Najskuplji proizvod od %s do %s je %s sa cijenom %.2f\n", datum1, datum2, maxArtikl, maxCijena);
    return 0;
}