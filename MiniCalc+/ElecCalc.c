#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h> // Required for strcmp
int main() {
						
	return 0;
}

void to_lowercase(char* str) { //To convert any sentence to lower case.
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
} // Fixed missing closing brace

float ElecCalc(int new_index, int old_index, int trans_coeff, char* sub_type, float t1, float t2, float t3, float t4, float discount, float other_taxes_services, float REPE, float RGPE, float contract_kw, float contribution) {
    float final_value = 0; // The final bil lamount including all tarifs
    float consumption = 0; // Consumption in Kwh
    float raw_price = 0; // Price without any tarifs
    float subscription_value; // Used by Sonelgaz  (a tarif)
    float total_tva = 0;
    float fixed_tax = 0;
    float habitation_tax; // Chnages from normal homes to establishements
    // float special_discounts; // Unused variable removed
    float HT;
    float TTC; // Fixed typo from TCC to TTC
    if (new_index == 0 || old_index == 0) return -1;
    if (new_index < old_index) return -1;

    consumption = (new_index - old_index) * trans_coeff;

    // to_lowercase(sub_type);

    // Fixed string comparison and char array argument
    if (strcmp(sub_type, "54m") == 0) {
        habitation_tax = 150;
        if (consumption < 126) {
            float t_price;
            t_price = 1.7787 * consumption;
            raw_price += t_price;
            total_tva += t_price * 0.09; // Fixed 9/100 integer division
        }
        else if (consumption >= 126 && consumption < 250) { // Fixed => to >=
            float t_price;
            t_price = 125 * 1.7787 + (consumption - 125) * 4.1789; // Fixed == to =
            raw_price += t_price;
            total_tva += t_price * 0.09;
        }
        else if (consumption >= 251 && consumption < 1000) {
            float t_price;
            t_price = 125 * 1.7787 + 125 * 4.1789 + (consumption - 250) * 4.8120;
            raw_price += t_price;
            total_tva += t_price * 0.19; // Fixed 19/100 integer division
        }
        else {
            float t_price;
            t_price = 125 * (1.7787 + 4.1789 + 4.8120) + (consumption - 125 * 3) * 5.4796; // Fixed missing multiplication *
            raw_price += t_price;
            total_tva += t_price * 0.09;
        }
    }
    else {
        habitation_tax = 800;
        float t_price = 0;
        if (consumption <= 250) {
            t_price = consumption * 4.1789;
            raw_price += t_price;
            total_tva += t_price * 0.09; // Fixed missing semicolon and division
        }
        else if (consumption > 250 && consumption < 1000) {
            t_price = 250 * 4.1789 + (consumption - 250) * 4.8120; // Changed += to =
            raw_price += t_price;
            total_tva += t_price * 0.09; // Fixed missing semicolon
        }
        else if (consumption >= 1000) { // Fixed missing parenthesis and made it >=
            t_price = 250 * (4.1789 + 4.8120) + (consumption - 1000) * 5.4796; // Fixed missing multiplication *
            raw_price += t_price;
            total_tva += t_price * 0.19; // Fixed missing semicolon
        }

        subscription_value = 4.37 * 3 * contract_kw;
        total_tva += subscription_value * 0.09;

        if (consumption > 70 && consumption < 100) fixed_tax = 25;
        if (consumption > 190 && consumption < 390) fixed_tax += 50;
        if (consumption > 390) fixed_tax += 100;
    }

    HT = raw_price + fixed_tax + other_taxes_services;
    TTC = HT + total_tva;
    final_value = TTC + 36; //36 represents the 'tembre'

    return final_value;
}
