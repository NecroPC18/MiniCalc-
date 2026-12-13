#ifndef ALGO_H
#define ALGO_H
typedef struct st {
        char phone_type[50];
        char internet_type[50];
        int local_minites;
        int global_minites;
        int favotite_minites;
        int same_type_minites;
        int phone_month;
        int internet_month_stealing;
        int internet_month_added;
        int connection_speed;
        int old_month;
        int old_year;
        int phone_price;
        int internet_price;
        int phone_tva;
        int internet_tva;
        int total_price;
        int total_price_tva;
         
    } st;
float internet_fix(int month_add,int month_sub , int *o_month, int *o_year);
void internet_bill_header(char subtype[10], int* months, int* connection_speed, int* asame_type_sec, int* asec_favorite, int* asec_local, int* asec_global, char atype_phone[20], int* months_int);
void internetbillcalc(char type[10], int months, int connection_speed,
                      int same_type_sec, int sec_favorite, int sec_local,
                      int sec_global, char type_phone[20], int mon_int,
                      int* cphone_price, int* cinternet_price,
                      int* cphone_tva, int* cinternet_tva,
                      int* ctotal_price, int* ctotal_price_tva);

st al();
#endif