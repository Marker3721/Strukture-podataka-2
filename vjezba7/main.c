#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

 typedef struct Dir{
    char name[20];
    struct Dir* next;
    struct Dir* dir;
 }Dir;  

 Dir* createDir(char* name);
 int md(Dir* current, char* name);
 Dir* cd(Dir* current, char* name);
 int dir(Dir* head);
 int freeDir(Dir* head);


 int main(){
    Dir head = {"C:",NULL,NULL};
    Dir* current = &head;
    int n = 0;
    while(n != 5){
        char name[20];
        printf("1 - md\n2 - cd dir\n3 - cd..\n4 - dir\n5 - izlaz\n");
        printf("Odabir: ");
        scanf("%d", &n);
        switch(n){
            case 1:
                printf("Ime direktorija: ");
                scanf("%19s", name);
                md(current, name);
                printf("radi");
                continue;
            case 2:
                printf("Ime direktorija: ");
                scanf("%19s", name);
                current = cd(current, name);
                continue;
            case 3:
                if(current->dir != NULL){
                    current = current->dir;
                }else{
                    printf("Vec si u root direktoriju\n");
                }
                continue;
            case 4:
                dir(&head);
                continue;
            case 5:
                freeDir(&head);
                break;
            default:
                printf("Krivi odabir\n");
                continue;
        }
    }
    return 0;
 }
Dir* createDir(char* name){
    Dir* newDir = (Dir*)malloc(sizeof(Dir));
    if (newDir == NULL){
        printf("Greska pri stvaranju novog direktorija\n");
        return NULL;
    }
    strncpy(newDir->name, name, sizeof(newDir->name));
    newDir->next = NULL;
    newDir->dir = NULL;
    return newDir;
}

int md(Dir* current, char* name){
    Dir* last = current;
    while (last->next != NULL){
        last = last->next;
    }
    Dir* newDir = createDir(name);

    newDir->dir = createDir(name);

    newDir->dir->dir = current;
    last->next = newDir;


    return 0;
 }

Dir* cd(Dir* current, char* name){
    Dir* d = current->next;
    while(d != NULL){
        if(strcmp(d->name, name) == 0){
            return d->dir;
        }
        d = d->next;
    }
    return NULL;
 }

int dir(Dir* head){
    Dir* d = head->next;
    while(d != NULL){
        printf("%s\n", d->name);
        dir(d->dir);
        d = d->next;
    }
    return 0;
 }

int freeDir(Dir* head){
    Dir* d = head->next;
    while(d != NULL){
        Dir* temp = d;
        d = d->next;
        freeDir(temp->dir);
        free(temp->dir);
        free(temp);
    }
    head->next = NULL;
    return 0;
 }
  

