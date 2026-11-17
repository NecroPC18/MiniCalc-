#pragma once
#ifndef DB_OPERATIONS_H
#define DB_OPERATIONS_H
int SaveElecGazDB(int client_id, int facture_id, int new_elec_index, int old_elec_index, int new_gaz_index, int old_gaz_index, float t1_elec, float t2_elec, float t3_elec, float t4_elec, float t1_gaz, float t2_gaz, float t3_gaz, float t4_gaz, float fixed_ht, float other, float ht, float total_tva9, float total_tva19, float total_tva, float fixed_consump, float habit_tax, float contrib, float repe, float rgpe, float ttc, int delay);

#endif // !DB_OPERATIONS_H
