#pragma once
#ifndef BILL_TYPES_H
#define BILL_TYPES_H
typedef struct {
    int client_id;
    int facture_id;
    int new_elec_index;
    int old_elec_index;
    int new_gaz_index;
    int old_gaz_index;
    float t1_elec, t2_elec, t3_elec, t4_elec;
    float t1_gaz, t2_gaz, t3_gaz, t4_gaz;
    float redevance_ht, other, ht;
    float gaz_ht, elec_ht;
    float total_tva9, total_tva19, total_tva;
    float fixed_consump, habit_tax, contrib, repe, rgpe;
    float ttc;
    int delay;
} ElecGazBill;
typedef struct {
    int client_id;
    int facture_id;
    int counter_id;
    int new_water_index;
    int old_water_index;
    float consumption;
    float t1_w, t2_w, t3_w, t4_w;
    float t1_s, t2_s, t3_s, t4_s;
    float ht,ttc;
    float tva9;
    float fixed_sanitation_fee, management_fee, water_quality_fee, water_economy_fee,fixed_water_fee;
    float water_cost, sanitation_cost;
    int delay;
} WaterBill;

typedef struct {
	int client_id;
	int facture_id;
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
} InternetPhoneBill;
typedef struct {
    char name[100];
    char family_name[100];
    int id;
    int elec_counter_id;
    int gaz_counter_id;
    int water_counter_id;
    char fix_sub_type[7];
    int fix_number;
    int internet_speed;
    char internet_type[6];
	char email[100];
} Client;
void GetDate(char* date_str); //Returns the date in DD-MM-YYYY format, and saves it in the pointer passed to the function.
int GenerateId(); //Generate a random 7-digits id.
#endif // !BILL_TYPES_H
