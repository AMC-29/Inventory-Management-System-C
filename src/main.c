#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "inventory.h"

//This c file acts as the controller

int main(){
    loadFromFile();
    int selection;
    if(!login()){
        printf("Access denied!\n");
        return 0;
    }

    do{

        printf("\n-------INVENTORY MANAGEMENT------\n");
        printf("1. Add a Product.\n");
        printf("2. Display Product details.\n");
        printf("3. Search a Product.\n");
        printf("4. Modify a Product.\n");
        printf("5. Delete a Product.\n");
        printf("6. Calculate Total Value of Inventory.\n");
        printf("7. Highest Value Product.\n");
        printf("8. Perform Category Count.\n");
        printf("8. Check a Sub-String.\n");
        printf("10. Concatenate Supplier name and category.\n");
        printf("11. Generate Summary Report. \n");
        printf("12. Exit\n");

        printf("Select your Service: ");
        scanf("%d", &selection);

        switch (selection){

            case 1: addP(); break;
            case 2: displayP(); break;
            case 3: searchP(); break;
            case 4: modifyP(); break;
            case 5: deleteP(); break;
            case 6: calcAvg(); break;
            case 7: highValueP(); break;
            case 8: catCountP(); break;
            case 9: searchSubString(); break;
            case 10: ConSupandCat(); break;
            case 11: generateReport(); break;
            case 12: printf("Exiting...!\n"); return 0;
            default: printf("Invalid choice..!!\n");
        }

    } while(selection != 12);

    return 0;
}
