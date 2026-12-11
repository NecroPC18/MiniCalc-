#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h> // Required for strcmp
#include <db_operations.h> //This header file is used to manipulate db operations
#include <BillTypes.h> // This header file is used to define the bill structure
ElecGazBill bill = { 0 }; // This is our custom type that will hold all the information about a bill.
// This varibale should be globale to be used in all the functions and it will be filled with the calculated values of the bill in each stage
void to_lowercase(char* str) { // To convert any sentence to lower case.
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}
float GazCalc(int new_index, int old_index, char* sub_type, float* tva9, float* tva19) //this fucntion should not be called from the int main.
{
    int consumption = (new_index - old_index) * 9.38; // Consumption in thermie unit.
	//can we creat a difference function that calculate the difference between new and old indexes optimisation 
    float gaz_tva9 = 0;
    float gaz_tva19 = 0;
    float total_price = 0;
    float raw_price = 0;
    float HT = 0; // Raw price before taxes
    to_lowercase(sub_type);
    if (consumption > 0) { // Check for negative consumption!
        float t_price = 0; // It represents the current tranch price.
        if (strcmp(sub_type, "23m") == 0) {
            if (consumption <= 1125) {  //the prof demande de declare des constant in place of using numbers to make easier the modification from rami
                t_price = consumption * 0.1682;
				bill.t1_gaz = t_price;
                raw_price += t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 1125 && consumption <= 2500) { // we can not use the condition >1125 optimization
                t_price = 1125 * 0.1582 + (consumption - 1125) * 0.1682;
                bill.t2_gaz = t_price;
                raw_price += t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
                t_price = 1125 * (0.1682 + 0.3245) + (consumption - 2500) * 0.4025;
                bill.t3_gaz = t_price;
                raw_price += t_price;
                gaz_tva19 += t_price * 0.19;  //this is not a problem in code but i want ask you is the tva is in form the price of t1 and t2 *0.09 and t3 and t4 * 0.19
            }
            else {
                t_price = 1125 * (0.1682 + 0.3245 + 0.4025) + (consumption - 1125 * 3) * 0.4599;
                bill.t4_gaz = t_price;
                raw_price += t_price;
                gaz_tva19 += t_price * 0.19;
            }
        }
        else {
            if (consumption <= 2500) {
                t_price = consumption * 0.3245;
                bill.t1_gaz = t_price;
                raw_price += t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
                t_price = 2500 * 0.3245 + (consumption - 2500) * 0.4025;
				bill.t2_gaz = t_price;
                raw_price += t_price;
                gaz_tva19 += t_price * 0.19;
            }
            else {
                t_price = 2500 * (0.3245 + 0.4025) + (consumption - 2500 * 2) * 0.4599;
                bill.t3_gaz = t_price;
                raw_price += t_price;
                gaz_tva19 += t_price * 0.19;
            }
        }
        *tva9 += gaz_tva9 * 0.09;
        *tva19 += gaz_tva19 * 0.19;
        HT = raw_price;
        return HT;
    }
}
void ElecGazCalc(int elec_new_index, int elec_old_index, int gaz_new_index, int gaz_old_index, char* sub_type, float discount, float other_taxes_services, float REPE, float RGPE, float contract_kw, float contribution) {
    float final_value = 0; // The final bill lamount including all tarifs
    float consumption = 0; // Consumption in Kwh
    float raw_price = 0; // Price without any tarifs
    float tva9 = 0; // TVA at 9%    
    float tva19 = 0; // TVA at 19%
    float total_tva9 = 0; // Total TVA at 9%
    float total_tva19 = 0; // Total TVA at 19%
    float RedevanceHT; // Used by Sonelgaz  (an HT tarif)
    float total_tva = 0; //Sum of tva9 and tva19
    float fixed_tax = 0; //Fixed tax
    float habitation_tax; // Changes from normal homes to establishements
    // float special_discounts; // Unused variable removed
    float HT;
    float TTC; // Fixed typo from TCC to TTC
    if (elec_new_index == 0 || elec_old_index == 0) return -1;
    if (elec_new_index < elec_old_index) {
        printf("Error: New index is less than old index\n");
        return -1;
    }   
    consumption = (elec_new_index - elec_old_index) * 1;
    bill.new_elec_index = elec_new_index;
    bill.old_elec_index = elec_old_index;
    bill.old_gaz_index = gaz_old_index;
    bill.new_gaz_index = gaz_new_index;
    // Fixed string comparison and char array argument
    if (strcmp(sub_type, "54m") == 0) {
        habitation_tax = 150;
        if (consumption < 126) {
            float t_price;
            t_price = 1.7787 * consumption;
            raw_price += t_price;
            tva9 += t_price * 0.09; // Fixed 9/100 integer division
        }
        else if (consumption >= 126 && consumption < 250) { // Fixed => to >=
            float t_price;
            t_price = 125 * 1.7787 + (consumption - 125) * 4.1789; // Fixed == to =
            raw_price += t_price;
            tva9 += t_price * 0.09;
        }
        else if (consumption >= 251 && consumption < 1000) {
            float t_price;
            t_price = 125 * 1.7787 + 125 * 4.1789 + (consumption - 250) * 4.8120;
            raw_price += t_price;
            tva19 += t_price * 0.19;
        }
        else {
            float t_price;
            t_price = 125 * (1.7787 + 4.1789 + 4.8120) + (consumption - 125 * 3) * 5.4796; // Fixed missing multiplication *
            raw_price += t_price;
            tva19 += t_price * 0.19;
        }
    }
    else {
        habitation_tax = 800;
        float t_price = 0;
        if (consumption <= 250) {
            t_price = consumption * 4.1789;
            raw_price += t_price;
            tva9 += t_price * 0.09;
        }
        else if (consumption > 250 && consumption < 1000) {
            t_price = 250 * 4.1789 + (consumption - 250) * 4.8120;
            raw_price += t_price;
            tva19 += t_price * 0.19; // Fixed missing semicolon
        }
        else if (consumption >= 1000) { // Fixed missing parenthesis and made it >=
            t_price = 250 * (4.1789 + 4.8120) + (consumption - 1000) * 5.4796; // Fixed missing multiplication *
            raw_price += t_price;
            tva19 += t_price * 0.19;
        }
        RedevanceHT = 4.37 * 3 * contract_kw + 28.5; //Calculated by: the agreed amount of electricity voltage *4.37 for the mounth + a fixed gaz subscription.
        total_tva9 = (tva9 + RedevanceHT) * 0.09;
        total_tva19 = tva19 * 0.19; //multiplication in 0.019 twice ?? 
        total_tva += total_tva9 + total_tva19;
        if (consumption > 70 && consumption < 100) fixed_tax = 25; //Fixed tax is a tax that is applied to all consumers based on their consumption.
        if (consumption > 190 && consumption < 390) fixed_tax += 50;
        if (consumption > 390) fixed_tax += 100;
    }
    float gaz_amount = GazCalc(gaz_new_index, gaz_old_index, sub_type, &total_tva9, &total_tva19); // the gaz function does not return a value and if u want to use the return value of gaz function u can only use only one parameter and put in it the called function in place of 2 parameters old index gaz and new index gaz
    HT = raw_price + gaz_amount + other_taxes_services + fixed_tax;
    TTC = HT + total_tva + fixed_tax + habitation_tax + contribution + REPE + RGPE;
    final_value = TTC + 36; //36 represents the 'tembre' value.
    //Complete all the bill structure with the calculated values. 
    bill.habit_tax = habitation_tax;
    bill.fixed_ht = RedevanceHT;
    bill.ht = HT;
    bill.fixed_consump = fixed_tax;
    bill.total_tva9 = total_tva9;
    bill.total_tva19 = total_tva19;
    bill.ttc = final_value;
    bill.repe = REPE;
    bill.rgpe = RGPE;
    bill.facture_id = GenerateId();
    char choice;
    printf("Do you want to save the bill? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        SaveElecGazDB(bill); // Save the bill structure to the database
    }
    printf("Do you want to send the bill over mail? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        // Call the email function to send the bill to the client
    }
    printf("Do you want to save the bill as an html file? (y/n): ");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        // Call the email function to send the bill to the client
    }
    //Here, we can send the email to the client by calling the email_function and passing the bill structure to it.
    // i am not understanding strongly how to create this function and if there is not anyone who knows and strongly understand how to do it say in discord and do it 
    //Also, call the bill_print void to print the bill from an html template.
    //We can make it return the bill structure to the main program, or directly print teh bills details using printf.
    // i dont inderstund these 2 last point from rami
}