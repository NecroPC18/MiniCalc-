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
    float fixed_ht, other, ht;
    float total_tva9, total_tva19, total_tva;
    float fixed_consump, habit_tax, contrib, repe, rgpe;
    float ttc;
    int delay;
} ElecGazBill;
#endif // !BILL_TYPES_H
