#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "inventory.h"

struct product p[MAX];
int count = 0;

//This c files acts as the core engine

void addP(){
    if(count >= MAX){
        printf("Inventory is full..!!\n");
        return;
    }
/*validataing id for duplicates*/
    for(int i=0; i<count; i++){
        if(p[i].id == p[count].id){
            printf("ID already exists!\n");
            return;
        }
    }
/*validating quantity and price*/
    if(p[count].quantity < 0){
        printf("Invalid quantity!\n");
        return;
    }

    if(p[count].unitPrice < 0){
        printf("Invalid price!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &p[count].id);

    printf("Enter product Name: ");
    scanf(" %19[^\n]", p[count].name);

    printf("Enter product category: ");
    scanf(" %19[^\n]", p[count].category);

    printf("Enter no of product quantity: ");
    scanf("%d", &p[count].quantity);

    printf("Enter the unit price: ");
    scanf("%f", &p[count].unitPrice);

    printf("Enter the Supplier name: ");
    scanf(" %19[^\n]", p[count].Supname);

    count++;
    saveToFile();
    logAction("Product Added");
    printf("Product added successfully..!\n");
}


void displayP(){
    if(count == 0){
        printf("No products in the inventory\n");
        return;
    }

    for(int i = 0; i < count; i++){
        printf("\nProduct ID:           %d", p[i].id);
        printf("\nProduct Name:         %s", p[i].name);
        printf("\nProduct Category:     %s", p[i].category);
        printf("\nProduct Quantity:     %d", p[i].quantity);
        printf("\nProduct Unit price:   %.2f", p[i].unitPrice);
        printf("\nProduct supplier name:%s\n", p[i].Supname);
    }
}


void searchP(){
    char name[20];

    printf("Enter product name: ");
    scanf(" %19[^\n]", name);

    for(int i = 0; i < count; i++){
        if(strcmp(name, p[i].name) == 0){
            printf("Product found.!!\n");
            printf("Product ID: %d\n", p[i].id);
            return;
        }
    }

    printf("Product not found!\n");
}


/*ID only used to control authorization access-not name*/
void modifyP(){
    int id;

    printf("Enter product ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++){
        if(id == p[i].id){

            printf("Enter new quantity: ");
            scanf("%d", &p[i].quantity);

            printf("Enter new Unit price: ");
            scanf("%f", &p[i].unitPrice);

            printf("Product modified successfully.!!\n");
            saveToFile();
            return;
        }
    }

    printf("Product not found!\n");
}


/*shifting mechanism to delete inputs*/
void deleteP() {
    int id;

    printf("Enter product ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++){
        if(id == p[i].id){

            for(int j = i; j < count - 1; j++){
                p[j] = p[j + 1];
            }

            count--;
            saveToFile();
            logAction("Product Deleted");
            printf("Product has been deleted..!!\n");
            return;
        }
    }

    printf("Product not found..!!\n");
}

/*calculating the total inventory value*/
void calcAvg(){
    float total = 0;

    for(int i = 0; i < count; i++){
        total += p[i].unitPrice * p[i].quantity;
    }

    printf("Total Inventory Value : %.2f\n", total);
}

void highValueP(){
    if(count == 0){
        printf("No products available.\n");
        return;
    }

    float value, maxValue = 0;
    int index = 0;

    for(int i = 0; i < count; i++){
        value = p[i].unitPrice * p[i].quantity;

        if(value > maxValue){
            maxValue = value;
            index = i;
        }
    }

    printf("Highest value product: %s\n", p[index].name);
    printf("Total value: %.2f\n", maxValue);
}


/*counitng by category*/
void catCountP(){
    char cat[20];
    int total = 0;

    printf("Enter category type: ");
    scanf(" %19[^\n]", cat);

    for(int i = 0; i < count; i++){
        if(strcmp(cat, p[i].category) == 0){
            total++;
        }
    }

    printf("Total products in category '%s': %d\n", cat, total);
}


/*syntax strstr(string, substring)*/
void searchSubString(){

    char substr[20];
    char tname[20];
    char tsub[20];

    printf("Enter substring: ");
    scanf(" %19[^\n]", substr);

    strcpy(tsub, substr);

    for(int i = 0; tsub[i] != '\0'; i++){
        tsub[i] = tolower(tsub[i]);
    }

    for(int i = 0; i < count; i++) {

        strcpy(tname, p[i].name);

        for(int j = 0; tname[j] != '\0'; j++){
            tname[j] = tolower(tname[j]);
        }

        if(strstr(tname, tsub) != NULL){
            printf("Substring found in name: %s\n", p[i].name);
        }
    }
}

/*concatenating supplier name with category*/
void ConSupandCat(){

    int id;
    char result[50];

    printf("Enter product ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++){

        if(p[i].id == id){

            strcpy(result, p[i].Supname);
            strcat(result, "-");
            strcat(result, p[i].category);

            printf("Combined Product Info: %s\n", result);
            return;
        }
    }

    printf("Product not found!\n");
}

//generating a report for the inventory content
void generateReport(){
    float total = 0;
    float max = 0;
    int index = 0;

    for(int i = 0; i < count; i++){
        float value = p[i].unitPrice * p[i].quantity;
        total += value;

        if(value > max){
            max = value;
            index = i;
        }
    }

    printf("\n----- INVENTORY REPORT -----\n");
    printf("Total Products: %d\n", count);
    printf("Total Inventory Value: %.2f\n", total);
    printf("Highest Value Product: %s\n", p[index].name);
}