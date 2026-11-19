#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
#include <BillTypes.h>
int SaveElecGazDB(ElecGazBill bill);
int SaveWaterDB(WaterBill bill);
//I need to implement functions to look for bills in the db using facture_id, to look for bills using client_id, to look for bills using the date of the bill, and to look for bills using the type of the bill (elec or gaz or water...)
#endif // !DB_OPERATIONS_H