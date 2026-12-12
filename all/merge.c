#include <stdio.h>
#include <string.h>
#include "merge.h"
// internet bill calculator
void internet_bill_header(char subtype[10], int* months, int* connection_speed, int* asame_type_sec, int* asec_favorite, int* asec_local, int* asec_global, char atype_phone[20], int* aphone_mon) {
    printf("please enter the following information:\n");
    printf("1. Choose internet type (fiber / adsl): \n");
    scanf("%s", subtype);

    printf("2. Enter the number of months: (it has to be more that 1 )\n");
    do { scanf("%d", months); } while (*months < 1);

    printf("3. Enter the connection speed: \n fiber (60, 120, 240, 480, 600, 1000, 1500) \n adsl (10, 15, 20, 50, 100)\n");
    scanf("%d", connection_speed);

    printf("4. Enter the number of telephone local minutes: \n");
    do { scanf("%d", asec_local); } while (*asec_local < 0);

    printf("4. Enter the number of telephone global minutes: \n");
    do { scanf("%d", asec_global); } while (*asec_global < 0);

    printf("4. Enter the number of telephone minutes: \n");
    do { scanf("%d", asec_favorite); } while (*asec_favorite < 0);

    printf("4. Enter the number of telephone minutes: \n");
    do { scanf("%d", asame_type_sec); } while (*asame_type_sec < 0);

    printf("please enter the following information:\n");
    printf("5. Choose phone type idoom fix 250 or idoom fix 500 or idoom fix 750: \n");
    scanf(" %[^\n]", atype_phone);
}

int internetbillcalc(char type[10], int months, int connection_speed, int same_type_sec, int sec_favorite, int sec_local, int sec_global, char type_phone[20]) {
    int internet_price = 0;
    int totalprice = 0;
    int f_price = 0;

    if (strcmp(type, "fiber") == 0) {
        switch (connection_speed) {
        case 60:
            internet_price = 2200 + 10;
            break;
        case 120:
            internet_price = 2400 + 10;
            break;
        case 240:
            internet_price = 2600 + 10;
            break;
        case 480:
            internet_price = 2800 + 10;
            break;
        case 600:
            internet_price = 3000 + 10;
            break;
        case 1000:
            internet_price = 3600 + 10;
            break;
        case 1500:
            internet_price = 4200 + 10;
            break;
        }
    }
    else if (strcmp(type, "adsl") == 0) {
        switch (connection_speed) {
        case 10:
            internet_price = 1600 + 10;
            break;
        case 15:
            internet_price = 2000 + 10;
            break;
        case 20:
            internet_price = 2150 + 10;
            break;
        case 50:
            internet_price = 2350 + 10;
            break;
        case 100:
            internet_price = 2550 + 10;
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
        return -1;
    }
    

    totalprice = internet_price + f_price + 16; // 16 حق الطباعة
    return totalprice;
}

void all() {
    int months;
    int connection_speed;

    char subtype[10];

    int fsame_type_sec;
    int fsec_favorite;
    int fsec_local;
    int fsec_global;
    char ftype_phone[20];
    int phone_month;

    internet_bill_header(subtype, &months, &connection_speed,&fsame_type_sec, &fsec_favorite, &fsec_local,&fsec_global, ftype_phone, &phone_month);

    int totalprice = internetbillcalc(subtype, months, connection_speed,fsame_type_sec, fsec_favorite,fsec_local, fsec_global, ftype_phone);

    printf("the total price is: %d\n", totalprice);
    
}