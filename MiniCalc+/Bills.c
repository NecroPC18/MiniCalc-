#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h> // Required for strcmp
#include <stdlib.h>
#include <ctype.h>
#include <HtmlHandler.h> // This header file is used to generate HTML invoices for the bills
#include <curl/curl.h> // This header file is used to send emails using libcurl and NightmareEclipsee wrapper.
#include <db_operations.h> //This header file is used to manipulate db operations
#include <BillTypes.h> // This header file is used to define the bill structure
#include <MailMaster.h> // This header file is used to send emails using libcurl
#include <time.h>
#include <bank.h>
ElecGazBill elec_gaz_bill = { 0 }; // This is our custom type that will hold all the information about a bill.
WaterBill water_bill = {0};
InternetPhoneBill g_bill = { 0 };
char choice;
// This varibale should be global to be used in all the functions and it will be filled with the calculated values of the bill in each stage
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
        else if (strcmp(sub_type, "23nm") == 0) {// batata didnt work i put 40 kw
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
void ElecGazCalc(int elec_new_index, int elec_old_index, int gaz_new_index, int gaz_old_index, char* elec_sub_type, char* gaz_sub_type, float discount, float other_taxes_services, float REPE, float RGPE, int contract_kw, float contribution, int ClientId, int* TotalReport, int* elec_id) {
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
	*elec_id = fact_id;
    char choice;
    SaveElecGazDB(elec_gaz_bill, TotalReport); // Save the bill structure to the database 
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
        printf("\033[34m[?] Choose 'e' for English, 'a' for Arabic:\033[0m");
        scanf(" %c", &choice);
		if (choice == 'e') { 
			print_elec_gaz_en(elec_gaz_bill); // Call the function to save the bill as an HTML file
		} else {
			print_elec_gaz_ar(elec_gaz_bill); // Call the function to save the bill as an HTML file
		}
            
    }
}

void WaterBillCalc(int water_new_index, int water_old_index, int consumer_type, int ClientId, int* TotalReport, int* water_id)
{//consumtion cant be caluclated for 54321 and 1234
    float tva9=0;
    float ht = 0; // amount befor taxes
    float consumption_amount = 0; // consumption in m3
    float sanitation_fee = 0;
    int fixed_water_fee = 0; // 
    int fixed_sanitation_fee = 0; // 
    float water_tariff = 0;//
    float sanitation_tariff = 0;//
    float water_cost = 0; // progressive price of water
    float sanitation_cost = 0; // progressive price of sanitation
    //int consumertype;//
    float tranche1 = 0, tranche2 = 0, tranche3 = 0, tranche4 = 0;//
    float water_tranche1_cost =0 , water_tranche2_cost = 0;//
    float water_tranche3_cost = 0, water_tranche4_cost = 0;//
    float management_fee = 0;
    float water_quality_fee = 0;
    float water_economy_fee = 0;
    float TTC = 0;
    float sanitation_tranche1_cost = 0, sanitation_tranche2_cost = 0;
    float sanitation_tranche3_cost = 0, sanitation_tranche4_cost = 0;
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
        water_cost = consumption_amount * 34.65; //It's not logical to double the cost 34 time!
        sanitation_cost = consumption_amount * 12.93;
    }
    else if (consumer_type == 3) {
      //  consumer_type = "Industrial consumer";
        fixed_water_fee = 4500;
        fixed_sanitation_fee = 2100;
        	water_cost = consumption_amount * 40.95; 
        	sanitation_cost = consumption_amount * 15.28;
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
    water_quality_fee = water_cost * 0.04;	// Water quality fee RQE  //instialzation error in water cost
    water_economy_fee = water_cost * 0.04;	// Water economy fee REE
    ht = water_cost + sanitation_cost + fixed_water_fee + fixed_sanitation_fee; //Total before taxes	
    tva9 += ht * 0.09;
    TTC = ht + tva9 + management_fee + water_quality_fee + water_economy_fee;
    //Fill the WaterBill structure with calculated values
    //DON'T FORGET THE COUNTER_ID
    GetClientColumnDB(ClientId, "water_counter_id",NULL, &water_bill.counter_id,"clients",1); //Get the counter id from the database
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
    *water_id = water_bill.facture_id;
    water_bill.client_id = ClientId;
    SaveWaterDB(water_bill, TotalReport); //Save the bill to the database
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
        if (choice == 'y' || choice == 'Y') {
            printf("\033[34m[?] Choose 'e' for English, 'a' for Arabic:\033[0m");
            scanf(" %c", &choice);
            if (choice == 'e') {
                print_water_en(water_bill); // Call the function to save the bill as an HTML file
            }
            else {
                print_water_ar(water_bill); // Call the function to save the bill as an HTML file
            }
        }
        // Call the email function to send the bill to the client
    }
}

void IntPhoneCalc(int client_id, char internet_type[], int connection_speed, int internet_months, const char phone_type[], int phone_months, int local_minutes, int international_minutes, int favorite_minutes, int same_type_minutes, int* TotalReport, int* intphone_id) {
    int net_rate = 0;
    double phone_raw = 0.0;
    g_bill.client_id = client_id;
    strcpy(g_bill.internet_type, internet_type);
    g_bill.connection_speed = connection_speed;
    g_bill.internet_months = internet_months;
    strcpy(g_bill.phone_type, phone_type);
    g_bill.phone_months = phone_months;
    g_bill.local_minutes = local_minutes;
    g_bill.international_minutes = international_minutes;
    g_bill.favorite_minutes = favorite_minutes;
    g_bill.same_type_minutes = same_type_minutes;
    if (strcmp(internet_type, "fiber") == 0) {
        switch (connection_speed) { 
        case 60:
            net_rate = 2200;
            break;
        case 120:
            net_rate = 2400;
            break;
        case 240:
            net_rate = 2600;
            break;
        case 480:
            net_rate = 2800;
            break;
        case 600:
            net_rate = 3000;
            break;
        case 1000:
            net_rate = 3600;
            break;
        case 1500:
            net_rate = 4200;
            break;
        default:
            printf("\033[31m[-] Connection speed is not supported by ALG-TELECOME\033[0m\n");
            net_rate = 0;
            return 0;
            break;
           
        }
    }
    else if (strcmp(internet_type, "adsl") == 0) {
        switch (connection_speed) {
        case 10:  net_rate = 1600; break;
        case 15:  net_rate = 2000; break;
        case 20:  net_rate = 2150; break;
        case 50:  net_rate = 2350; break;
        default:  net_rate = 0;    break;
        }
    }

    if (strcmp(phone_type, "fix250") == 0) {
        phone_raw = phone_months * 250.0 + same_type_minutes * 3.0 +
            favorite_minutes * 4.0 + local_minutes * 8.0 +
            international_minutes * 8.0 * 3.15;
    }
    else if (strcmp(phone_type, "fix500") == 0) {
        phone_raw = phone_months * 500.0 + favorite_minutes * 3.0 +
            local_minutes * 5.0 +
            international_minutes * 5.0 * 0.8 * 3.15;
    }
    else if (strcmp(phone_type, "fix750") == 0) {
        phone_raw = phone_months * 750.0 + favorite_minutes * 2.0 +
            local_minutes * 3.0 +
            international_minutes * 3.0 * 0.7 * 3.15;
    }
    g_bill.internet_price = internet_months * net_rate + 10;
    g_bill.phone_price = (int)phone_raw;
    g_bill.internet_tva = (int)(0.19 * g_bill.internet_price);
    g_bill.phone_tva = (int)(0.19 * g_bill.phone_price);
    g_bill.total_price = g_bill.internet_price + g_bill.phone_price;
    g_bill.total_price_tva = g_bill.total_price + g_bill.internet_tva + g_bill.phone_tva;
    g_bill.facture_id = GenerateId();
	*intphone_id = g_bill.facture_id;
    SaveIntPhoneDB(g_bill, TotalReport);
    printf("\033[34m[?]Do you want to send the bill over mail? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        char* html_content = build_int_phone_bill_html(&g_bill); //Build the html content for the bill.
        char email[100] = "";
        GetMailById(client_id, email); //Get the user email address from DB
        MailMessage msg = { 0 };
        msg.from = "minicalcservices@pcserver.ddns.net";
        msg.username = "minicalcservices@pcserver.ddns.net";
        msg.to = email;
        msg.smtp_url = "smtp://pcserver.ddns.net:587";
        msg.password = "onlytest";
        msg.html_body = html_content;
        msg.subject = "Internet and Phone bill";
        if (MailSend(&msg) != -1) {
            printf("\033[32m[+] Bill was sent through mail to %s\033[0m\n", email);
        }
        free(html_content); //To free up memory because html_content is too big.
    }
    printf("\033[34m[?]Do you want to save the bill as an html file? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        if (choice == 'y' || choice == 'Y') {
            printf("\033[34m[?] Choose 'e' for English, 'a' for Arabic:\033[0m");
            scanf(" %c", &choice);
            if (choice == 'e') {
                print_internet_phone_en(g_bill); // Call the function to save the bill as an HTML file
            }
            else {
                print_internet_phone_ar(g_bill); // Call the function to save the bill as an HTML file
            }
        }
    }
}
void PrintTotalReport(int* TotalReport, int* elec_id, int* water_id, int* intphone_id, int client_id) {
    if (TotalReport == NULL || *TotalReport < 3) {
        return;
    }

    if (*elec_id == 0 && *water_id == 0 && *intphone_id == 0) {
        return; // Cannot show annexB
    }

    printf("\033[34m[?] Do you want to print the total report? (y or n): \033[0m");
    char choice;
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        // Initialize variables to 0.0f so missing bills don't cause garbage values
        float elecgaz_ht = 0.0f, water_ht = 0.0f, intphone_ht = 0.0f;
        float elecgaz_ttc = 0.0f, water_ttc = 0.0f, intphone_ttc = 0.0f;
        float elec_gaz_tva = 0.0f, water_tva = 0.0f, phone_tva = 0.0f, int_tva = 0.0f;

        // Search Electricity/Gas data if a bill ID exists
        if (*elec_id > 0) {
            GetClientColumnDB(*elec_id, "ht", NULL, &elecgaz_ht, "elec_gaz_bills", 0);
            GetClientColumnDB(*elec_id, "ttc", NULL, &elecgaz_ttc, "elec_gaz_bills", 0);
            GetClientColumnDB(*elec_id, "total_tva", NULL, &elec_gaz_tva, "elec_gaz_bills", 0);
        }

        // Fetch Water data if a bill ID exists
        if (*water_id > 0) {
            GetClientColumnDB(*water_id, "ht", NULL, &water_ht, "water_bills", 0);
            GetClientColumnDB(*water_id, "ttc", NULL, &water_ttc, "water_bills", 0);
            GetClientColumnDB(*water_id, "tva", NULL, &water_tva, "water_bills", 0);
        }

        // Fetch Internet and Phone data if a bill id exists
        if (*intphone_id > 0) {
            GetClientColumnDB(*intphone_id, "total_price", NULL, &intphone_ht, "int_phone_bills", 0);
            GetClientColumnDB(*intphone_id, "total_price_tva", NULL, &intphone_ttc, "int_phone_bills", 0);
            GetClientColumnDB(*intphone_id, "phone_tva", NULL, &phone_tva, "int_phone_bills", 0);
            GetClientColumnDB(*intphone_id, "internet_tva", NULL, &int_tva, "int_phone_bills", 0);
        }

        float intphone_tva = phone_tva + int_tva;
        float before_vat_total = elecgaz_ht + water_ht + intphone_ht;
        float total_tva = elec_gaz_tva + water_tva + intphone_tva;
        float after_vat_total = elecgaz_ttc + water_ttc + intphone_ttc;

        char date_str[11] = "";
        GetDate(date_str);
        int index = 1;

        // Table which shows annexB testing in a beautiful way. (AI helped with it honestly)
        printf("\033[34m[%d] Client ID: %d | Date: %s\033[0m\n", index, client_id, date_str);
        printf("+--------------------+------------+---------------+---------------+---------------+\n");
        printf("| Service            | Bill ID    | Before TVA    |     (TVA)     | After TVA     |\n");
        printf("+--------------------+------------+---------------+---------------+---------------+\n");
        printf("| Electricity & Gas  | %-10d | %13.2f | %13.2f | %13.2f |\n", *elec_id, elecgaz_ht, elec_gaz_tva, elecgaz_ttc);
        printf("| Water              | %-10d | %13.2f | %13.2f | %13.2f |\n", *water_id, water_ht, water_tva, water_ttc);
        printf("| Internet & Phone   | %-10d | %13.2f | %13.2f | %13.2f |\n", *intphone_id, intphone_ht, intphone_tva, intphone_ttc);
        printf("+--------------------+------------+---------------+---------------+---------------+\n");
        printf("| TOTAL              | -          | %13.2f | %13.2f | %13.2f |\n", before_vat_total, total_tva, after_vat_total);
        printf("+--------------------+------------+---------------+---------------+---------------+\n");

        pay(after_vat_total); //Execute Rami paiment function!
    }

    // Reset counters and IDs whether the user answered 'y' or 'n' to reset the AnexB.
    *TotalReport = 0;
    *elec_id = 0;
    *water_id = 0;
    *intphone_id = 0;
}