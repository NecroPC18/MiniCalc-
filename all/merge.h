#ifndef MERGE_H
#define MERGE_H
void internet_bill_header(char subtype[10], int* months, int* connection_speed, int* asame_type_sec, int* asec_favorite, int* asec_local, int* asec_global, char atype_phone[20], int* aphone_mon);
int internetbillcalc(char type[10], int months, int connection_speed, int same_type_sec, int sec_favorite, int sec_local, int sec_global, char type_phone[20]) ;

void all();
#endif