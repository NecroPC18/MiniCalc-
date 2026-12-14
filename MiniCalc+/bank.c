#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "bank.h"

void pay(float pay_amount) {
    int count = 0;
    int num;

    typedef struct acc {
        char username[50];
        char password[50];
        int money;
    } acc;

    acc all[200];


    FILE *sto = fopen("accounts.txt", "r");



    if (sto != NULL) {


        while (fscanf(sto, "%s %s %d", all[count].username, all[count].password, &all[count].money) == 3) {

            count++;


        }

        fclose(sto);
    }



    int f; 

    bool found = false;
    do {
        printf("do you want to create a new account 0 for no 1 for yes \n");
        scanf("%d", &f);
    }while (f != 0 && f != 1);
    

    if(f == 1) {
        printf("enter your username and password \n");
        scanf("%s %s", all[count].username, all[count].password);
        printf("enter your initial money \n");
        scanf("%d", &all[count].money);
        printf("account created successfully \n");
        count++;
    }

    do {
        printf("do you want to access your account 0 for n, 1 for yes \n");
        scanf("%d", &f);


    }while (f != 0 && f != 1);




    if(f==1){
        f=2;
        do {
            printf("enter your username\n");
            char input_username[50];
            scanf("%s", input_username);
            printf("enter your password\n");
            char input_password[50];   
            scanf("%s", input_password);
            for(int i=0; i<count; i++) {
                if(strcmp(all[i].username, input_username) == 0 && strcmp(all[i].password, input_password) == 0) {
                    printf("access granted. Your balance is: %d\n", all[i].money);
                    num =i;
                    i=count; 
                    f=3;
                }
            }


            if(f!=3){
                printf("access denied. do you want to try again 0 for no, 1 for yes \n");
                scanf("%d", &f);
            }


        } while ( f==1);
        

        if (f==3) {


            printf("do you want to add money to your account 0 for no, 1 for yes \n");
            int add;
            scanf("%d", &add);
            if(add == 1) {
                printf("enter the amount you want to add\n");
                int amount;
                scanf("%d", &amount);
                all[num].money += amount;
                printf("money added successfull Your new balance is: %d\n", all[num].money);
            }
            else {
                printf("no money added. Your balance is: %d\n", all[num].money);
            }

            if(all[num].money < pay_amount) {
                printf("insufficient funds Your balance is: %d\n", all[num].money);
            }


            else {


                all[num].money -= pay_amount;

                printf("payment successful Your new balance is: %d\n", all[num].money);


            }
            
        }


    }

    
    
    
    

    sto = fopen("accounts.txt", "w");

    for (int i = 0; i < count; i++) {


        fprintf(sto, "%s %s %d\n", all[i].username, all[i].password, all[i].money);


    }

    fclose(sto);

}
