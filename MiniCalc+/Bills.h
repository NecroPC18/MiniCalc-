#pragma once
#ifndef BILLS_H
#define BILLS_H
void WaterBillCalc(int water_new_index, int water_old_index, int consumer_type, int ClientId); //Create and calculate a water bill based on the new and old water index and the consumer type (1 for domestic, 2 for commercial, 3 for industrial, 4 for institutional).
void ElecGazCalc(int elec_new_index, int elec_old_index, int gaz_new_index, int gaz_old_index, char* elec_sub_type, char* gaz_sub_type, float discount, float other_taxes_services, float REPE, float RGPE, int contract_kw, float contribution, int ClientId); //Create and calculate an electricity and gas bill based on the new and old electricity and gas index, the subscription type, the discount, other taxes and services, REPE, RGPE, contract kW and contribution. The calculated values are stored in an ElecGazBill structure.
void IntPhoneCalc(
    int client_id,
    char internet_type[],
    int connection_speed,
    int month_add,
    int month_sub,
    int *o_month,
    int *o_year,
    const char phone_type[],
    int phone_months,
    int local_minutes,
    int international_minutes,
    int favorite_minutes,
    int same_type_minutes
);
#endif // BILLS_H
