#include <stdio.h>
#include "inventory.h"

//This c file acts as the storage system

void saveToFile() {
    FILE *fp = fopen("inventory.dat", "wb");

    if(fp == NULL){
        printf("File error!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(p, sizeof(struct product), count, fp);

    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("inventory.dat", "rb");

    if(fp == NULL) return;

    fread(&count, sizeof(int), 1, fp);
    fread(p, sizeof(struct product), count, fp);

    fclose(fp);
}