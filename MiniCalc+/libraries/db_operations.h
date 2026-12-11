#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
#include <BillTypes.h>
void SaveElecGazDB(ElecGazBill bill); //Save Electricity and Gaz bill to db.
void SaveWaterDB(WaterBill bill); //Save Water bill to db.
void SaveInternetDB(InternetBill bill); //Save Internet bill to db.
void InsertUser(int id, int elec_counter_id, int gaz_counter_id, int water_counter_id, int internet_subscription, char* name, char* family_name); //Add new client to db.
int  ClientExists(int client_id); //check if the client exists or not.
void UpdateClientDB(char* new_name, char* new_family_name, int new_elec_counter_id, int new_gaz_counter_id, int new_water_counter_id, int client_id); //Modify a client information in db.
void DeleteClientDB(int client_id); //Delete a client and all the associated bills from db.
void SearchBills(int client_id, int bill_type, char* date); //Search bills in the db. 0 for ElecGazBill, 1 for WaterBill, 2 for InternetBill. Date should be DD-MM-YYYY formate.
int ClientSubscriptionExists(int client_id, int subscription_type); //Check if a client has a specific subscription type. 0 for electricity and gaz, 1 for water, 2 for internet.
#endif // !DB_OPERATIONS_H