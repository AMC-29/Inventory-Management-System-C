#include <stdio.h>
#include <string.h>
#include "inventory.h"

//This c file acts as the support system

void logAction(char action[]) {
    FILE *fp = fopen("log.txt", "a");

    if(fp == NULL) return;

    fprintf(fp, "%s - %s\n", __TIME__, action);
    fclose(fp);
}

/*login-function*/
int login() {
    char user[20], pass[20];
    printf("Enter Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);
    if(strcmp(user, "admin") == 0 && strcmp(pass, "1234")==0){
        logAction("Login Success");
        return 1;
    }

    logAction("Login Failed");
    return 0;
}