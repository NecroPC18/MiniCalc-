#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include "algo.h"

    

int error_flag =0;


float internet_fix(int month_add,int month_sub , int *o_month, int *o_year) {
    float month_stealing=0;
    typedef struct Date {
        int month;
        int year;
    } Date;
    time_t now = time(NULL);
    struct tm today = *localtime(&now); 

    Date d;
    d.month = today.tm_mon + 1;
    d.year = today.tm_year + 1900;

    

    
    
    

    if(d.year + 1 <= *o_year){
        error_flag=1;
        month_stealing = -1;
        return -1;

    }
    
    else if(d.year == *o_year && d.month < *o_month){
        error_flag=1;
        month_stealing = -1;
        return -1;
    }
    
    
    
    else {
        
        

        if(((d.year - *o_year)*12 + d.month - *o_month)< month_sub){
            month_stealing=-((d.year - *o_year)*12 + d.month - *o_month) + month_sub ;
        }
        else {
            month_stealing = 0;
            
        }


    }
    *o_month = d.month;
    
    *o_year = d.year;
    return month_add + month_stealing;
        

        
}


void internet_bill_header(char subtype[10], int* months, int* connection_speed, int* asame_type_sec, int* asec_favorite, int* asec_local, int* asec_global, char atype_phone[20], int* months_int) {
    printf("please enter the following information:\n");
    printf("1. Choose internet type (fiber / adsl): \n");
    scanf("%s", subtype);

    printf("2. Enter the connection speed: \n fiber (60, 120, 240, 480, 600, 1000, 1500) \n adsl (10, 15, 20, 50, 100)\n");
    scanf("%d", connection_speed);

    printf("3. Enter the number of months of phone: (it has to be more that 1 )\n");
    do { scanf("%d", months); } while (*months < 1);

    

    printf("4. Enter the number of telephone local minutes: \n");
    do { scanf("%d", asec_local); } while (*asec_local < 0);

    printf("4. Enter the number of telephone global minutes: \n");
    do { scanf("%d", asec_global); } while (*asec_global < 0);

    printf("4. Enter the number of the favorite phone number minutes: \n");
    do { scanf("%d", asec_favorite); } while (*asec_favorite < 0);

    printf("4. Enter the number of the same type phone minutes: \n");
    do { scanf("%d", asame_type_sec); } while (*asame_type_sec < 0);

    
    printf("5. Choose phone type idoom fix 250 or idoom fix 500 or idoom fix 750: \n");
    scanf(" %[^\n]", atype_phone);
}

void internetbillcalc(char type[10], int months, int connection_speed, int same_type_sec, int sec_favorite, int sec_local, int sec_global, char type_phone[20] ,int mon_int, int* cphone_price,int* cinternet_price,int* cphone_tva,int* cinternet_tva,int* ctotal_price,int* ctotal_price_tva) {
    int internet_prix = 0;
    int totalprice = 0;
    int f_price = 0;

    if (strcmp(type, "fiber") == 0) {
        switch (connection_speed) {
        case 60:
            internet_prix =mon_int* 2200 + 10;
            break;
        case 120:
            internet_prix =mon_int* 2400 + 10;
            break;
        case 240:
            internet_prix = mon_int*2600 + 10;
            break;
        case 480:
            internet_prix = mon_int*2800 + 10;
            break;
        case 600:
            internet_prix = mon_int*3000 + 10;
            break;
        case 1000:
            internet_prix = mon_int*3600 + 10;
            break;
        case 1500:
            internet_prix = mon_int*4200 + 10;
            break;
        }
    }
    else if (strcmp(type, "adsl") == 0) {
        switch (connection_speed) {
        case 10:
            internet_prix =mon_int* 1600 + 10;
            break;
        case 15:
            internet_prix =mon_int* 2000 + 10;
            break;
        case 20:
            internet_prix =mon_int* 2150 + 10;
            break;
        case 50:
            internet_prix =mon_int* 2350 + 10;
            break;
        case 100:
            internet_prix =mon_int* 2550 + 10;
            break;
        }
    }

    if (strcmp(type_phone, "idoom fix 250") == 0) {
        f_price = months*250 + same_type_sec * 3 + sec_favorite * 4 + sec_local * 8 + sec_global * 8 * 3.15;
    }
    else if (strcmp(type_phone, "idoom fix 500") == 0) {
        f_price = months*500 + sec_favorite * 3 + sec_local * 5 + sec_global * 5 * 0.8 * 3.15;
    }
    else if (strcmp(type_phone, "idoom fix 750") == 0) {
        f_price =months* 750 + sec_favorite * 2 + sec_local * 3 + sec_global * 3 * 0.7 * 3.15;
    }
    else {
        
    }
    
    *cinternet_price=internet_prix;
    *cphone_price=f_price;
    *cinternet_tva=0.19*internet_prix;
    *cphone_tva=0.19*f_price;
    *ctotal_price=internet_prix+f_price;
    *ctotal_price_tva=internet_prix+f_price+0.19*internet_prix+0.19*f_price;
    
    
}










st al(){
    char phone_type[50];
    char internet_type[50];
    int local_minites;
    int global_minites;
    int favotite_minites;
    int same_type_minites;
    int phone_month;
    int internet_month_stealing=0;
    int internet_month_added=0;
    int connection_speed;
    int old_month=11;
    int old_year=2026;
    int phone_price=0;
    int internet_price=0;
    int phone_tva=0;
    int internet_tva=0;
    int total_price=0;
    int total_price_tva=0;

    
    
    bool add=false;
    
    printf("do you want to add a month 1 for yes or 0 for no \n");
    scanf("%bool" ,&add);
    if (add==true){
        printf("enter the amount of month you want to add \n");
        scanf("%d" ,&internet_month_added);

    }
    else{
        internet_month_added=0;
    }



    
    internet_month_stealing=internet_fix(internet_month_added,internet_month_stealing, &old_month, &old_year);
    
    
    
    

    

    
    
    
    
    

    internet_bill_header(internet_type, &phone_month, &connection_speed,&same_type_minites, &favotite_minites, &local_minites,&global_minites, phone_type, &internet_month_stealing);

    internetbillcalc(internet_type, phone_month, connection_speed,same_type_minites, favotite_minites,local_minites, global_minites, phone_type,internet_month_stealing, &phone_price, &internet_price,&phone_tva,&internet_tva, &total_price, &total_price_tva);      
    
   st all;

    strcpy(all.phone_type, phone_type);
    strcpy(all.internet_type, internet_type);
    all.local_minites = local_minites;
    all.global_minites = global_minites;
    all.favotite_minites = favotite_minites;
    all.same_type_minites = same_type_minites;
    all.phone_month = phone_month;
    all.internet_month_stealing = internet_month_stealing;
    all.internet_month_added = internet_month_added;
    all.connection_speed = connection_speed;
    all.old_month = old_month;
    all.old_year = old_year;
    all.phone_price = phone_price;
    all.internet_price = internet_price;
    all.phone_tva = phone_tva;
    all.internet_tva = internet_tva;
    all.total_price = total_price;
    all.total_price_tva = total_price_tva;
    return all;

}
