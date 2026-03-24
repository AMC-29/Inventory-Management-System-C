#ifndef INVENTORY_H
#define INVENTORY_H

#define MAX 20

// Structure
struct product {
    int id;
    char name[20];
    char category[20];
    int quantity;
    float unitPrice;
    char Supname[20];
};

struct inventorySlots {
    int totalInventVal;
    float AvgPrice;
};

// Global variables
extern struct product p[MAX];
extern int count;

// Function declarations

// inventory.c
void addP();
void displayP();
void searchP();
void modifyP();
void deleteP();
void calcAvg();
void highValueP();
void catCountP();
void searchSubString();
void ConSupandCat();
void generateReport();

// file.c
void saveToFile();
void loadFromFile();

// utils.c
int login();
void logAction(char action[]);

#endif