#ifndef WATER_H
#define WATER_H

typedef struct {
    int client_id;
    int facture_id;
    int counter_id;
    int new_water_index;
    int old_water_index;
    float consumption;
    float t1_w, t2_w, t3_w, t4_w;
    float t1_s, t2_s, t3_s, t4_s;
    float ht, ttc;
    float tva9;
    float fixed_sanitation_fee, management_fee, water_quality_fee, water_economy_fee, fixed_water_fee;
    float water_cost, sanitation_cost;
    int delay;
} WaterBill;

void print_water_en(WaterBill bill);
void print_water_ar(WaterBill bill);

#endif