#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
#include <BillTypes.h>
int SaveElecGazDB(ElecGazBill bill);
//I need to implement to look for bills in the db using bill_id, to llok for bills using client_id, to look for bills using the date of the bill, and to look for bills using the type of the bill (elec or gaz or water...)
#endif // !DB_OPERATIONS_H
