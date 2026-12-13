#ifndef ALGO_H
#define ALGO_H

typedef struct {
    char internet_type[50];
    int connection_speed;
    int internet_months;
    char phone_type[50];
    int phone_months;
    int local_minutes;
    int international_minutes;
    int favorite_minutes;
    int same_type_minutes;
    int internet_price;
    int phone_price;
    int internet_tva;
    int phone_tva;
    int total_price;
    int total_price_tva;
} InternetPhoneBill;

extern InternetPhoneBill g_bill;

void IntPhoneCalc(const char internet_type[],
    int connection_speed,
    int internet_months,
    const char phone_type[],
    int phone_months,
    int local_minutes,
    int international_minutes,
    int favorite_minutes,
    int same_type_minutes);

#endif