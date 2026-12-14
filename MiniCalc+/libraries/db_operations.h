#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
#include <BillTypes.h>
void SaveElecGazDB(ElecGazBill bill,int* TotalReport); //Save Electricity and Gaz bill to db.
void SaveWaterDB(WaterBill bill, int* TotalReport); //Save Water bill to db.
void SaveIntPhoneDB(InternetPhoneBill bill, int* TotalReport); //Save Internet bill to db.
void InsertClient(Client cl); //Add new client to db.
int  ClientExists(int client_id); //check if the client exists or not.
void UpdateClientDB(Client modified_cl); //Modify a client information in db.
void DeleteClientDB(int client_id); //Delete a client and all the associated bills from db.
void SearchBills(int client_id, int bill_type, char* date); //Search bills in the db. 0 for ElecGazBill, 1 for WaterBill, 2 for InternetBill. Date should be DD-MM-YYYY formate.
int ClientSubscriptionExists(int client_id, int subscription_type); //Check if a client has a specific subscription type. 0 for electricity and gaz, 1 for water, 2 for internet.
void GetMailById(int client_id, char* email); //Get the email of a client by its id. The email should be stored in the pointer passed to the function.);
void GetClientColumnDB(int specific_id,  char* column, char* out_txt, float* out_float, char* table_name, int UseClientId); //Get a specific column value of a client by its id.
#endif // !DB_OPERATIONS_H