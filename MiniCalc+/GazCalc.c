#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h> // Required for strcmp
int main() {

	return 0;
}
void to_lowercase(char* str) { //To convert any sentence to lower case.
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
} 
float GazCalc(int new_index, int old_index, int trans_coeff, char* sub_type, float t1, float t2, float t3, float t4, float discount, float other_taxes_services, float REPE, float RGPE, float contract_kw, float contribution)
{
    int consumption = (new_index - old_index)*trans_coeff; //Consumption in thermie unit.
    float total_price = 0;
    float tva = 0;
    float fixed_subscribtion=0;
    float net = 0; // The price without 'timbre'
    float raw_price = 0;
    float habitation_tax = 0;
    float HT = 0; // Raw price before taxes
    float ttc = 0;
    to_lowercase(sub_type);
    if (consumption > 0) { // Check for negative consumption!
        float t_price = 0; // It represents the current tranch price.
        if (sub_type == "23m") {
            habitation_tax = 100;
            if (consumption <= 1125) {
                t_price= consumption * 0.1682;
                raw_price += t_price;
                tva += t_price * 0.09;
            }
            else if (consumption > 1125 && consumption <= 2500) {
                t_price = 1125*0.1582 + (consumption -1125) * 0.1682;
                raw_price += t_price;
                tva += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
               t_price = 1125 * (0.1682 + 0.3245) + (consumption - 2500) * 0.4025;
               raw_price += t_price;
               tva += t_price * 0.19;
            }
            else {
               t_price = 1125 * (0.1682 + 0.3245 + 0.4025) + (consumption - 1125 * 3) * 0.4599;
               raw_price += t_price;
               tva += t_price * 0.19;
            }
        }
        else {
            habitation_tax = 400;
            if (consumption <= 2500) {
               t_price = consumption * 0.3245;
               raw_price += t_price;
               tva += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
               t_price = 2500 * 0.3245 + (consumption - 2500) * 0.4025;
               raw_price += t_price;
               tva += t_price * 0.19;
            }
            else {
                t_price = 2500 * (0.3245+0.4025) + (consumption - 2500*2) * 0.4599;
                raw_price += t_price;
                tva += t_price * 0.19;
            }
        }
        fixed_subscribtion = 28.5 * 3;
        HT = raw_price + fixed_subscribtion;
        tva += fixed_subscribtion * 0.09; // We add the fixed subscription tva.
        ttc = HT + tva;
        net = ttc + habitation_tax + RGPE + other_taxes_services;
        total_price = net + floorf(net / 100.00);
    }
}