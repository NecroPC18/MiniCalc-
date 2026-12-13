#include <stdio.h>
#include <string.h>
#include "algo.h"

InternetPhoneBill g_bill;

void IntPhoneCalc(const char internet_type[],int connection_speed,int internet_months,  const char phone_type[],int phone_months, int local_minutes, int international_minutes, int favorite_minutes, int same_type_minutes) {     
    int net_rate = 0;
    double phone_raw = 0.0;
    strcpy(g_bill.internet_type, internet_type);
    g_bill.connection_speed = connection_speed;
    g_bill.internet_months = internet_months;
    strcpy(g_bill.phone_type, phone_type);
    g_bill.phone_months = phone_months;
    g_bill.local_minutes = local_minutes;
    g_bill.international_minutes = international_minutes;
    g_bill.favorite_minutes = favorite_minutes;
    g_bill.same_type_minutes = same_type_minutes;
    if (strcmp(internet_type, "fiber") == 0) {
        switch (connection_speed) {
        case 60:   
            net_rate = 2200; 
            break;
        case 120: 
            net_rate = 2400;
            break;
        case 240: 
            net_rate = 2600; 
            break;
        case 480: 
            net_rate = 2800;
            break;
        case 600:  
            net_rate = 3000;
            break;
        case 1000:
            net_rate = 3600;
            break;
        case 1500: 
            net_rate = 4200;
            break;
        default:  
            net_rate = 0;   
            break;
        }
    }
    else if (strcmp(internet_type, "adsl") == 0) {
        switch (connection_speed) {
        case 10:  net_rate = 1600; break;
        case 15:  net_rate = 2000; break;
        case 20:  net_rate = 2150; break;
        case 50:  net_rate = 2350; break;
        case 100: net_rate = 2550; break;
        default:  net_rate = 0;    break;
        }
    }

    if (strcmp(phone_type, "fix250") == 0) {
        phone_raw = phone_months * 250.0 + same_type_minutes * 3.0 +
            favorite_minutes * 4.0 + local_minutes * 8.0 +
            international_minutes * 8.0 * 3.15;
    }
    else if (strcmp(phone_type, "fix500") == 0) {
        phone_raw = phone_months * 500.0 + favorite_minutes * 3.0 +
            local_minutes * 5.0 +
            international_minutes * 5.0 * 0.8 * 3.15;
    }
    else if (strcmp(phone_type, "fix750") == 0) {
        phone_raw = phone_months * 750.0 + favorite_minutes * 2.0 +
            local_minutes * 3.0 +
            international_minutes * 3.0 * 0.7 * 3.15;
    }
    g_bill.internet_price = internet_months * net_rate + 10;
    g_bill.phone_price = (int)phone_raw;
    g_bill.internet_tva = (int)(0.19 * g_bill.internet_price);
    g_bill.phone_tva = (int)(0.19 * g_bill.phone_price);
    g_bill.total_price = g_bill.internet_price + g_bill.phone_price;
    g_bill.total_price_tva = g_bill.total_price + g_bill.internet_tva + g_bill.phone_tva;
    
}