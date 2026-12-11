#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
#include <BillTypes.h>
void SaveElecGazDB(ElecGazBill bill);
void SaveWaterDB(WaterBill bill);
void SaveInternetDB(InternetBill bill);
void InsertUser(int id, int elec_counter_id, int gaz_counter_id, int water_counter_id, char* name, char* family_name);
void UpdateClientDB(char* new_name, char* new_family_name, int new_elec_counter_id, int new_gaz_counter_id, int new_water_counter_id, int client_id);
void DeleteClientDB(int client_id);
void SearchBills(int client_id, int bill_type, char* date); //0 for ElecGazBill, 1 for WaterBill, 2 for InternetBill. Date should be DD-MM-YYYY formate.
//I need to implement functions to look for bills in the db using facture_id, to look for bills using client_id, to look for bills using the date of the bill, and to look for bills using the type of the bill (elec or gaz or water...)
#endif // !DB_OPERATIONS_H