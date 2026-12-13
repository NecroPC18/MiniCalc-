#ifndef HT_H
#define HT_H

typedef struct {
	int client_id;
	int facture_id;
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
void print_internet_phone_en(InternetPhoneBill bill);
void print_internet_phone_ar(InternetPhoneBill bill);


#endif