#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h> // Required for strcmp
#include <curl/curl.h>
#include <db_operations.h> //This header file is used to manipulate db operations
#include <BillTypes.h> // This header file is used to define the bill structure
#include <MailMaster.h> // This header file is used to send emails using libcurl
ElecGazBill elec_gaz_bill = { 0 }; // This is our custom type that will hold all the information about a bill.
WaterBill water_bill = {0};
// This varibale should be globale to be used in all the functions and it will be filled with the calculated values of the bill in each stage
void to_lowercase(char* str) { // To convert any sentence to lower case.
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}
void GazCalc(int new_index, int old_index, char* sub_type, float* gaz_ht9, float* gaz_ht19) //this fucntion should not be called from the int main.
{
    int consumption = (new_index - old_index) * 9.38; // Consumption in thermie unit.
    //can we creat a difference function that calculate the difference between new and old indexes optimisation 
    float gaz_tva9 = 0;
    float gaz_tva19 = 0;
    float total_price = 0;
    float HT = 0; // Raw price before taxes
    to_lowercase(sub_type);
    if (consumption > 0) { // Check for negative consumption!
        float t_price = 0; // It represents the current tranch price.
        if (strcmp(sub_type, "23m") == 0) {
            if (consumption <= 1125) {  //the prof demande de declare des constant in place of using numbers to make easier the modification from rami
                t_price = consumption * 0.1682;
                elec_gaz_bill.t1_gaz = t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 1125 && consumption <= 2500) { // we can not use the condition >1125 optimization
                t_price = 1125 * 0.1582 + (consumption - 1125) * 0.1682;
                elec_gaz_bill.t2_gaz = t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
                t_price = 1125 * (0.1682 + 0.3245) + (consumption - 2500) * 0.4025;
                elec_gaz_bill.t3_gaz = t_price;
                gaz_tva19 += t_price * 0.19;  //this is not a problem in code but i want ask you is the tva is in form the price of t1 and t2 *0.09 and t3 and t4 * 0.19
            }
            else {
                t_price = 1125 * (0.1682 + 0.3245 + 0.4025) + (consumption - 1125 * 3) * 0.4599;
                elec_gaz_bill.t4_gaz = t_price;
                gaz_tva19 += t_price * 0.19;
            }
        }
        else if (strcmp(*sub_type, "23nm") == 0) {
            if (consumption <= 2500) {
                t_price = consumption * 0.3245;
                elec_gaz_bill.t1_gaz = t_price;
                gaz_tva9 += t_price * 0.09;
            }
            else if (consumption > 2500 && consumption <= 7500) {
                t_price = 2500 * 0.3245 + (consumption - 2500) * 0.4025;
                elec_gaz_bill.t2_gaz = t_price;
                gaz_tva19 += t_price * 0.19;
            }
            else {
                t_price = 2500 * (0.3245 + 0.4025) + (consumption - 2500 * 2) * 0.4599;
                elec_gaz_bill.t3_gaz = t_price;
                gaz_tva19 += t_price * 0.19;
            }
        }
        else {
            printf("\033[31m[-] Unknown electricity subscription type\033[0m\n");
            return;
        }
        *gaz_ht9 += (elec_gaz_bill.t1_gaz + elec_gaz_bill.t2_gaz);// *0.09
        *gaz_ht19 += (elec_gaz_bill.t3_gaz + elec_gaz_bill.t4_gaz); //*0.19    
    }
    else {
        printf("\033[31m[-] New gaz index is less than old gaz index\033[0m\n");
        return;
    }
}
void ElecGazCalc(int elec_new_index, int elec_old_index, int gaz_new_index, int gaz_old_index, char* elec_sub_type, char* gaz_sub_type, float discount, float other_taxes_services, float REPE, float RGPE, int contract_kw, float contribution, int ClientId) {
    float final_value = 0; // The final bill amount including all tarifs
    float consumption = 0; // Consumption in Kwh
    float ht_elec_price = 0; // Price without any tarifs
    float ht_gaz_price = 0; // Initialize the gaz price
    float elec_ht9 = 0; // HT at 9%    
    float elec_ht19 = 0; // HT at 19%
    float gaz_ht9 = 0; // HT at 9%    
    float gaz_ht19 = 0; // HT at 19%
    float total_tva9 = 0; // Total TVA at 9%
    float total_tva19 = 0; // Total TVA at 19%
    float RedevanceHT=0; // Used by Sonelgaz  (an HT tarif)
    float total_tva = 0; //Sum of tva9 and tva19
    float fixed_tax = 0; //Fixed tax
    float habitation_tax; // Changes from normal homes to establishements
    // float special_discounts; // Unused variable removed
    float HT;
    float TTC; // Fixed typo from TCC to TTC
    if (elec_new_index < elec_old_index) {
        printf("\033[31m[-] New electricity index is less than old electricity index\033[0m\n");
        return -1;
    }
    consumption = (elec_new_index - elec_old_index) * 1;
    elec_gaz_bill.new_elec_index = elec_new_index;
    elec_gaz_bill.old_elec_index = elec_old_index;
    elec_gaz_bill.old_gaz_index = gaz_old_index;
    elec_gaz_bill.new_gaz_index = gaz_new_index;
    // Fixed string comparison and char array argument
    if (strcmp(elec_sub_type, "54m") == 0) {
        habitation_tax = 150;
        if (consumption < 126) {
            float t_price;
            t_price = 1.7787 * consumption;
			elec_gaz_bill.t1_elec = t_price;
        }
        else if (consumption >= 126 && consumption < 250) { // Fixed => to >=
            float t_price;
            elec_gaz_bill.t1_elec = 125 * 1.7787;
            t_price = (consumption - 125) * 4.1789; // Fixed == to =
            elec_gaz_bill.t2_elec = t_price;
        }
        else if (consumption >= 251 && consumption < 1000) {
            float t_price;
            t_price = (consumption - 250) * 4.8120;
            elec_gaz_bill.t1_elec = 125 * 1.7787;
            elec_gaz_bill.t2_elec = 125 * 4.1789;
            elec_gaz_bill.t3_elec = t_price;
        }
        else {
            float t_price;
            t_price = 125 * (1.7787 + 4.1789 + 4.8120) + (consumption - 125 * 3) * 5.4796; // Fixed missing multiplication *
            elec_gaz_bill.t1_elec = 125 * 1.7787;
            elec_gaz_bill.t2_elec = 125 * 4.1789;
            elec_gaz_bill.t3_elec = 125 * 4.8120;
            elec_gaz_bill.t4_elec = t_price;
        }
		elec_ht9 += elec_gaz_bill.t1_elec  + elec_gaz_bill.t2_elec ;
		elec_ht19 += elec_gaz_bill.t3_elec+ elec_gaz_bill.t4_elec ;
    }
    else if(strcmp(elec_sub_type, "54nm") == 0) {
        habitation_tax = 800;
        float t_price = 0;
        if (consumption <= 250) {
            t_price = consumption * 4.1789;
            elec_gaz_bill.t1_elec = t_price;
        }
        else if (consumption > 250 && consumption < 1000) {
            t_price =  (consumption - 250) * 4.8120;
            elec_gaz_bill.t1_elec = 250 * 4.1789;
            elec_gaz_bill.t2_elec = t_price;
        }
        else if (consumption >= 1000) { // Fixed missing parenthesis and made it >=
            t_price =  (consumption - 1000) * 5.4796; // Fixed missing multiplication *
            elec_gaz_bill.t1_elec = 250 * 4.1789;
            elec_gaz_bill.t2_elec = 250 * 4.8120;
            elec_gaz_bill.t3_elec = t_price;       
        }
        elec_ht9 += elec_gaz_bill.t1_elec ;
        elec_ht19 += elec_gaz_bill.t2_elec + elec_gaz_bill.t3_elec ;
        ht_elec_price = elec_ht9 + elec_ht19;
        if (consumption > 70 && consumption < 100) fixed_tax = 25; //Fixed tax is a tax that is applied to all consumers based on their consumption.
        if (consumption > 190 && consumption < 390) fixed_tax += 50;
        if (consumption > 390) fixed_tax += 100;
    }
    else {
        printf("\033[31m[-] Unknown electricity subscription type\033[0m\n");
        return;
    }
	ht_elec_price = elec_ht9 + elec_ht19;  
    RedevanceHT = 4.37 * 3 * contract_kw + 28.5; //Calculated by: the agreed amount of electricity voltage *4.37 for the mounth + a fixed gaz subscription. 
    GazCalc(gaz_new_index, gaz_old_index, gaz_sub_type, &gaz_ht9, &gaz_ht19); // the gaz function does not return a value and if u want to use the return value of gaz function u can only use only one parameter and put in it the called function in place of 2 parameters old index gaz and new index gaz  
    total_tva9 = (elec_ht9 + gaz_ht9 + RedevanceHT) * 0.09;
    total_tva19 = (elec_ht19 + gaz_ht19) * 0.19; //multiplication in 0.019 twice ?? 
    total_tva += total_tva9 + total_tva19;
    HT = ht_elec_price + ht_gaz_price + other_taxes_services + fixed_tax;
    TTC = HT + total_tva + fixed_tax + habitation_tax + contribution + REPE + RGPE;
    final_value = TTC + 36; //36 represents the 'tembre' value.
    //Complete all the bill structure with the calculated values. 
	int fact_id = GenerateId();
    elec_gaz_bill.habit_tax = habitation_tax;
    elec_gaz_bill.redevance_ht = RedevanceHT;
    elec_gaz_bill.ht = HT;
	elec_gaz_bill.gaz_ht = ht_gaz_price;
	elec_gaz_bill.elec_ht = ht_elec_price;
    elec_gaz_bill.fixed_consump = fixed_tax;
    elec_gaz_bill.total_tva9 = total_tva9;
    elec_gaz_bill.total_tva19 = total_tva19;
	elec_gaz_bill.total_tva = total_tva;
    elec_gaz_bill.ttc = final_value;
    elec_gaz_bill.repe = REPE;
    elec_gaz_bill.rgpe = RGPE;
    elec_gaz_bill.facture_id = fact_id;
    elec_gaz_bill.client_id = ClientId;
    char choice;
    SaveElecGazDB(elec_gaz_bill); // Save the bill structure to the database 
    printf("\033[34m[?]Do you want to send the bill over mail? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
	char* html_content = build_elec_gaz_bill_html(&elec_gaz_bill); //Build the html content for the bill.
    char email[100] = "";   
    GetMailById(ClientId, email); //Get the uuser email address   
	   MailMessage msg = { 0 };
       msg.from = "minicalcservices@pcserver.ddns.net";
       msg.username = "minicalcservices@pcserver.ddns.net";
       msg.to = email;
       msg.smtp_url = "smtp://pcserver.ddns.net:587";
	   msg.password = "onlytest";
       msg.html_body = html_content;
       msg.subject = "Electricity and Gaz Bill";
       if (MailSend(&msg) != -1) {
        printf("\033[32m[+] Bill was sent through mail to %s\033[0m\n", email);
       }
       free(html_content); //To free up memory.
    }
    printf("\033[34m[?]Do you want to save the bill as an html file? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        //	savehtml(elec_gaz_bill); // Call the function to save the bill as an HTML file
            // Call the email function to send the bill to the client
    }
}


void WaterBillCalc(int water_new_index, int water_old_index, int consumer_type, int ClientId)
{
    float tva9=0;
    float ht = 0; // amount befor taxes
    float consumption_amount = 0; // consumption in m3
    float sanitation_fee = 0;
    int fixed_water_fee; // 
    int fixed_sanitation_fee; // 
    float water_tariff;//
    float sanitation_tariff;//
    float water_cost; // progressive price of water
    float sanitation_cost; // progressive price of sanitation
    //int consumertype;//
    float tranche1 = 0, tranche2 = 0, tranche3 = 0, tranche4 = 0;//
    float water_tranche1_cost, water_tranche2_cost;//
    float water_tranche3_cost, water_tranche4_cost;//
    float management_fee;
    float water_quality_fee;
    float water_economy_fee;
    float TTC;
    float sanitation_tranche1_cost, sanitation_tranche2_cost;
    float sanitation_tranche3_cost, sanitation_tranche4_cost;
    /*
    printf("Choose consumer type:\n");
        printf("type 1 for: domestic consumer\n");
        printf("type 2 for: commercial consumer\n");
        printf("type 3 for: Industrial consumer\n");
        scanf("%d", &consumertype);
    */
    consumption_amount = water_new_index - water_old_index;
	if (consumption_amount < 0) { //Check if the consumption amount is negative.
		printf("\033[31m[-] New water index is less than old water index\033[0m\n");
		return;
	}
	if (consumer_type == 1) { //1 means domestic consumer, 2 means commercial consumer, 3 means industrial consumer, 4 means institutional consumer
        fixed_water_fee = 240;
        fixed_sanitation_fee = 60;
       // consumer_type = "domestic consumer";
        if (consumption_amount <= 25)
        {
            tranche1 = consumption_amount;
        }
        else if (consumption_amount <= 55)
        {
            tranche1 = 25;
            tranche2 = consumption_amount - 25;
        }
        else if (consumption_amount <= 82)
        {
            tranche1 = 25;
            tranche2 = 30;
            tranche3 = consumption_amount - 55;
        }
        else
        {
            tranche1 = 25;
            tranche2 = 30;
            tranche3 = 27;
            tranche4 = consumption_amount - 82;
        }
        sanitation_tranche1_cost = tranche1 * 2.35;
        sanitation_tranche2_cost = tranche2 * 7.64;
        sanitation_tranche3_cost = tranche3 * 12.93;
        sanitation_tranche4_cost = tranche4 * 15.28;
        water_tranche1_cost = tranche1 * 6.30;
        water_tranche2_cost = tranche2 * 20.48;
        water_tranche3_cost = tranche3 * 34.65;
        water_tranche4_cost = tranche4 * 40.95;
        water_cost = water_tranche1_cost + water_tranche2_cost
            + water_tranche3_cost + water_tranche4_cost;
        sanitation_cost = sanitation_tranche1_cost + sanitation_tranche2_cost
            + sanitation_tranche3_cost + sanitation_tranche4_cost;
    }
    else if (consumer_type == 2) {
     //   consumer_type = "commercial consumer";
        fixed_water_fee = 450;
        fixed_sanitation_fee = 4500;
        //water_cost = consumption_amount * 34.65; //It's not logical to double the cost 34 time!
        //sanitation_cost = consumption_amount * 12.93;
    }
    else if (consumer_type == 3) {
      //  consumer_type = "Industrial consumer";
        fixed_water_fee = 4500;
        fixed_sanitation_fee = 2100;
        //	water_cost = consumption_amount * 40.95; It's not logical to double the cost 40 time! Med Amine
        //	sanitation_cost = consumption_amount * 15.28; Med Amine
    }
    else if (consumer_type == 4) {
      //consumer_type = "Institutional consumer";
        fixed_water_fee = 4500;
        fixed_sanitation_fee = 2100;
    }
    else {
        printf("\033[31m[-] Invalid consumer type\033[0m\n");
    }
    management_fee = consumption_amount * 3;// Management fee RDG
    water_quality_fee = water_cost * 0.04;	// Water quality fee RQE
    water_economy_fee = water_cost * 0.04;	// Water economy fee REE
    ht = water_cost + sanitation_cost + fixed_water_fee + fixed_sanitation_fee; //Total before taxes	
    tva9 += ht * 0.09;
    TTC = ht + tva9 + management_fee + water_quality_fee + water_economy_fee;
    //Fill the WaterBill structure with calculated values
    //DON'T FORGET THE COUNTER_ID
    water_bill.old_water_index = water_old_index;
    water_bill.new_water_index = water_new_index;
    water_bill.water_cost = water_cost;
    water_bill.sanitation_cost = sanitation_cost;
    water_bill.consumption = consumption_amount;
    water_bill.fixed_sanitation_fee = fixed_sanitation_fee;
    water_bill.ht = ht;
    water_bill.ttc = TTC;
    water_bill.water_quality_fee = water_quality_fee;
    water_bill.management_fee = management_fee;
    water_bill.fixed_water_fee = fixed_water_fee;
    water_bill.water_economy_fee = water_economy_fee;
    water_bill.t1_s = sanitation_tranche1_cost;
    water_bill.t2_s = sanitation_tranche2_cost;
    water_bill.t3_s = sanitation_tranche3_cost;
    water_bill.t4_s = sanitation_tranche4_cost;
    water_bill.t1_w = water_tranche1_cost;
    water_bill.t2_w = water_tranche2_cost;
    water_bill.t3_w = water_tranche3_cost;
    water_bill.t4_w = water_tranche4_cost;
    water_bill.tva9 = tva9;
    water_bill.facture_id = GenerateId();
    water_bill.client_id = ClientId;
    SaveWaterDB(water_bill); //Save the bill to the database
    char choice;
    printf("\033[34m[?]Do you want to send the bill over mail? (y/n):\033[0m");  
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        char* html_content = build_water_bill_html(&water_bill); //Build the html content for the bill.
        char email[100] = "";
        GetMailById(ClientId, email); //Get the uuser email address   
        MailMessage msg = { 0 };
        msg.from = "minicalcservices@pcserver.ddns.net";
        msg.username = "minicalcservices@pcserver.ddns.net";
        msg.to = email;
        msg.smtp_url = "smtp://pcserver.ddns.net:587";
        msg.password = "onlytest";
        msg.html_body = html_content;
        msg.subject = "Water Bill";
        if (MailSend(&msg) != -1) {
            printf("\033[32m[+] Bill was sent through mail to %s\033[0m\n", email);
        }
        free(html_content); //To free up memory.  
    }
    printf("\033[34m[?]Do you want to save the bill as an html file? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {

        // Call the email function to send the bill to the client
    }
}
void internet_bill_header(int* choose_type , char* subtype[10] , int* months , int* connection_speed , int* telephone_min) {
	printf("please enter the following information:\n");
	printf("1. Choose internet type (1 for fiber , 2 for adsl): \n");
	do { scanf("%d", choose_type); } while (*choose_type != 1 && *choose_type != 2);
	if (*choose_type == 1) {
		subtype[0] = "fiber";;
	}
	else if (*choose_type == 2) {
		subtype[0] = "adsl";;
	}
	printf("2. Enter the number of months: (it has to be more that 1 )\n");
	 do {scanf("%d", months);} while (*months < 1);
	printf("3. Enter the connection speed: \n fiber (60, 120, 240, 480, 600, 1000, 1500) \n adsl (10, 15, 20, 50, 100)\n");
    scanf("%d", connection_speed);
printf("4. Enter the number of telephone minutes: \n");
	do { scanf("%d", telephone_min); } while (*telephone_min < 0);
}
int internetbillcalc( int choose_type , int months ,int connection_speed , int telephone_min) {
	int internet_price = 0; 
	int telephone_price = 0;  
    int totalprice = 0; 
	if (choose_type == 1) { 
		switch (connection_speed) {    
		case 60: (connection_speed == 60);
			internet_price = 2200 + 10;
			break;
		case 120: (connection_speed == 120);
			internet_price = 2400 + 10;              
			break;
		case 240: (connection_speed == 240);
			internet_price = 2600 + 10;
			break;
		case 480: (connection_speed == 480);
			internet_price = 2800 + 10;
			break;
		case 600: (connection_speed == 600);
			internet_price = 3000 + 10;
			break;
		case 1000: (connection_speed == 1000);
			internet_price = 3600 + 10;
			break;
		case 1500: (connection_speed == 1500);
			internet_price = 4200 + 10;
			break;
		}
	}
	else if (choose_type == 2) { 
		switch (connection_speed) {                      
		case 10: (connection_speed == 10);
			internet_price = 1600 ;
			break;
		case 15: (connection_speed == 15);
			internet_price = 2000 ;
			break;
		case 20: (connection_speed == 20);
			internet_price = 2150 ;
			break;
		case 50: (connection_speed == 50);
			internet_price = 2350 ;
			break;
		case 100: (connection_speed == 100);
			internet_price = 2550 ;
			break;	
		}
	}
internet_price = internet_price*months;
telephone_price =(250 * months) + ( 8 * telephone_min);    // 250 monthly pay and 8da per min for the month.
totalprice = internet_price + telephone_price + 16;  //16 حق الطباعة
return totalprice;
}
