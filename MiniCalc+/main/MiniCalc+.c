#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <BillTypes.h>
#include <db_operations.h>
#include <Bills.h>

int count = 0;
int* TotalReport = &count;
//int* TotalReport; // This variable is used to keep track of the total number of bills generated during the program's execution. It is initialized to zero at the start of the program and incremented each time a new bill is created. This allows for easy tracking and reporting of the total number of bills generated, which can be useful for auditing and analysis purposes.
//*TotalReport = 0; // Initialize the total report counter to zero at the start of the program
int elec_id = 0, water_id = 0, intphone_id = 0;
int show_menu() {
    int choice = 0;
    printf("\033[36m+--------------------------------------+\033[0m\n");
    printf("\033[36m|\033[0m        \033[1;33mMINICALC+ MAIN MENU\033[0m           \033[36m|\033[0m\n");
    printf("\033[36m+--------------------------------------+\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m1\033[0m] Add New Client                  \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m2\033[0m] Delete Client                   \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m3\033[0m] Update Client Information       \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m4\033[0m] Check Client Subscriptions      \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m5\033[0m] Search Bills                    \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[32m6\033[0m] Calculate Bills                 \033[36m|\033[0m\n");
    printf("\033[36m|\033[0m  [\033[31m0\033[0m] Exit                            \033[36m|\033[0m\n");
    printf("\033[36m+--------------------------------------+\033[0m\n");
    printf("\n  \033[1mSelect an option:\033[0m ");

    if (scanf("%d", &choice) != 1) {
        while (getchar() != '\n'); // Clear bad input (like letters)
        return -1;
    }
    return choice;
}
int main() {
	srand((unsigned int)time(NULL)); // This is important to generate different random numbers each time the program runs. Because C is a crap!
    printf(
        "$$\\      $$\\ $$\\           $$\\  $$$$$$\\            $$\\                     \n"
        "$$$\\    $$$ |\\__|          \\__|$$  __$$\\           $$ |             $$\\    \n"
        "$$$$\\  $$$$ |$$\\ $$$$$$$\\  $$\\ $$ /  \\__| $$$$$$\\  $$ | $$$$$$$\\    $$ |   \n"
        "$$\\$$\\$$ $$ |$$ |$$  __$$\\ $$ |$$ |       \\____$$\\ $$ |$$  _____|$$$$$$$$\\ \n"
        "$$ \\$$$  $$ |$$ |$$ |  $$ |$$ |$$ |       $$$$$$$ |$$ |$$ /      \\__$$  __|\n"
        "$$ |\\$  /$$ |$$ |$$ |  $$ |$$ |$$ |  $$\\ $$  __$$ |$$ |$$ |         $$ |   \n"
        "$$ | \\_/ $$ |$$ |$$ |  $$ |$$ |\\$$$$$$  |\\$$$$$$$ |$$ |\\$$$$$$$\\    \\__|   \n"
        "\\__|     \\__|\\__|\\__|  \\__|\\__| \\______/  \\_______|\\__| \\_______|          \n"
    ); 
       	printf("\033[33m[!] Please choose a service:\033[0m\n");
        while (1) {
            int choice = show_menu();
            switch (choice) {
            int cl_id;
            Client cl;
                case 1:  // Add New Client          
                    printf("\033[33m[!] Enter the client name:\033[0m\n");
                    scanf("%s", cl.name);
					printf("\033[33m[!] Enter the client family name:\033[0m\n");
					scanf("%s", cl.family_name);			
                    printf("\033[33m[!] Enter the Electricity counter id: (positive integers only)\033[0m\n");
                    do {
                    } while (scanf("%d", &cl.elec_counter_id) != 1 || cl.elec_counter_id <= 0);
                    printf("\033[33m[!] Enter the Gaz counter id: (positive integers only)\033[0m\n");
                    do {
                   }while(scanf("%d", &cl.gaz_counter_id)!=1 || cl.gaz_counter_id <= 0);        
                    printf("\033[33m[!] Enter the Water counter id: (positive integers only)\033[0m\n");
                    do {
                    } while (scanf("%d", &cl.water_counter_id) != 1 || cl.water_counter_id <= 0);
                    printf("\033[33m[!] Enter the client email:\033[0m\n");
                    scanf("%s", cl.email);
                    printf("\033[33m[!] Enter the client landline number: (negative number to skip)\033[0m\n");            
                    scanf("%d", &cl.fix_number);
					if (cl.fix_number <= 0) {						
				
                    }
                    else {
                        printf("\033[33m[!] Enter the client landline subscription type (fix250/fix500/fix750):\033[0m\n");
                        scanf("%s", cl.fix_sub_type);
                        printf("\033[33m[!] Enter the client internet type: (adsl or fiber)\033[0m\n");
                        do {
                        } while (scanf("%s", cl.internet_type) == 0 && (strcmp(cl.internet_type, "adsl") != 0 || strcmp(cl.internet_type, "fiber") != 0));
                        printf("\033[33m[!] Enter the client internet speed: (10/15/20/50 Mbps for adsl and 60/120/240/480/600/1000/1500 Mbps for fiber) \033[0m\n");
                        scanf("%d", &cl.internet_speed);
                    }			
                    InsertClient(cl);
                    break;
                case 2:                 
                    // Delete Client
                    printf("\033[33m[!] Enter the client id: (integers only)\033[0m\n");
                    scanf("%d", &cl_id);
                    DeleteClientDB(cl_id);
                    break;
                case 3:          
                    // Update Client Information
                   
                    
                        // Update Client Information
                        printf("\033[33m[!] Enter the client id: (integers only)\033[0m\n");
                        scanf("%d", &cl_id);
                        while (getchar() != '\n'); // Clear buffer after scanf

                        if (ClientExists(cl_id) != 1) {
                            fprintf(stderr, "\033[31m[-] Cannot find the requested client %d\033[0m\n", cl_id);
                        }
                        else {
                            Client cl = { 0 }; // Zero-initialize all fields
                            cl.id = cl_id;

                            printf("\033[33m[!] Enter the client name: (leave blank to keep current)\033[0m\n");
                            fgets(cl.name, sizeof(cl.name), stdin);
                            cl.name[strcspn(cl.name, "\n")] = '\0';
                            if (cl.name[0] == ' ') cl.name[0] = '\0';

                            printf("\033[33m[!] Enter the client family name: (leave blank to keep current)\033[0m\n");
                            fgets(cl.family_name, sizeof(cl.family_name), stdin);
                            cl.family_name[strcspn(cl.family_name, "\n")] = '\0';
                            if (cl.family_name[0] == ' ') cl.family_name[0] = '\0';

                            printf("\033[33m[!] Enter the Electricity counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                            scanf("%d", &cl.elec_counter_id);

                            printf("\033[33m[!] Enter the Gaz counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                            scanf("%d", &cl.gaz_counter_id);

                            printf("\033[33m[!] Enter the Water counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                            scanf("%d", &cl.water_counter_id);
                            while (getchar() != '\n'); // Clear newline before fgets!

                            printf("\033[33m[!] Enter the client email: (leave it blank to skip)\033[0m\n");
                            fgets(cl.email, sizeof(cl.email), stdin);
                            cl.email[strcspn(cl.email, "\n")] = '\0';
                            if (cl.email[0] == ' ') cl.email[0] = '\0';

                            printf("\033[33m[!] Enter the client landline number: (negative number to skip)\033[0m\n");
                            scanf("%d", &cl.fix_number);
                            while (getchar() != '\n'); // Clear newline before fgets!

                            printf("\033[33m[!] Enter the client landline subscription type: (leave it empty to skip)\033[0m\n");
                            fgets(cl.fix_sub_type, sizeof(cl.fix_sub_type), stdin);
                            cl.fix_sub_type[strcspn(cl.fix_sub_type, "\n")] = '\0';
                            if (cl.fix_sub_type[0] == ' ') cl.fix_sub_type[0] = '\0';

                            printf("\033[33m[!] Enter the client internet type: (leave it blank to skip)\033[0m\n");
                            fgets(cl.internet_type, sizeof(cl.internet_type), stdin);
                            cl.internet_type[strcspn(cl.internet_type, "\n")] = '\0';
                            if (cl.internet_type[0] == ' ') cl.internet_type[0] = '\0';

                            printf("\033[33m[!] Enter the client internet speed (negative number to skip): \033[0m\n");
                            scanf("%d", &cl.internet_speed);
                            while (getchar() != '\n'); // Clear newline for next menu loop

                            UpdateClientDB(cl);
                        }
                    
                    break;
                case 4:
					int subscription_type;             
                    printf("\033[33m[!] Enter the subscription type: (0 for electricity and gaz, 1 for water, 2 for internet)\033[0m\n");
                    scanf("%d", &subscription_type);
                    printf("\033[33m[!] Enter the client id: (integers only)\033[0m\n");
                    do {
					} while (scanf("%d", &cl_id) != 1 || cl_id <= 0);    //force the user to enter positive integers.             
                    // Check Client Subscriptions
			     	if(ClientSubscriptionExists(cl_id, subscription_type)==1){
                        printf("\033[32m[+] Client has the specified subscription.\033[0m\n");
                    }
                    else{
                        printf("\033[31m[-] Client does not have the specified subscription.\033[0m\n");
                    }
                    break;
                case 5:
					char date[11];
                    // Search Bills
                    printf("\033[33m[!] Enter the subscription type: (0 for electricity and gaz, 1 for water, 2 for internet)\033[0m\n");
                    scanf("%d", &subscription_type);
                    printf("\033[33m[!] Enter the client id: (integers only)\033[0m\n");
                    scanf("%d", &cl_id);
                    printf("\033[33m[!] Enter the date (DD-MM-YYYY): \033[0m\n");
                    scanf("%s", date);
                    SearchBills(cl_id, subscription_type, date);
                    break;
				case 6:
                    printf("\033[33m[!] Enter the subscription type: (0 for electricity and gaz, 1 for water, 2 for internet)\033[0m\n");
                    scanf("%d", &subscription_type);
					switch (subscription_type) {
					case 0:
						int new_index_elec, old_index_elec, new_index_gaz, old_index_gaz,contract_kw;
						float discount, REPE, RGPE, contribution, other_taxes_services;
                        char elec_sub_type[3], gaz_sub_type[3];   
                        printf("\033[33m[!] Enter client id: \033[0m\n");
                        scanf("%d", &cl_id);
                        if(ClientExists(cl_id)) {
                            if (ClientSubscriptionExists(cl_id, 0) ==0) {
                                printf("\033[31m[-] The client exists, but doesn't have an electricity and gas subscription.\033[0m\n");
                                break;
                            }
                        } else {
                            printf("\033[31m[-] Client does not exist.\033[0m\n");
                            break;
                        }    
                        printf("\033[33m[!] Enter electricity new index: \033[0m\n");
						scanf("%d", &new_index_elec);
                        printf("\033[33m[!] Enter electricity old index: \033[0m\n");
                        scanf("%d", &old_index_elec);
                        printf("\033[33m[!] Enter gaz new index: \033[0m\n");
                        scanf("%d", &new_index_gaz);
                        printf("\033[33m[!] Enter gaz old index: \033[0m\n");
                        scanf("%d", &old_index_gaz);
                        printf("\033[33m[!] Enter electricity subscription type (54m or 54nm): \033[0m\n");
                        scanf("%s", &elec_sub_type);
                        printf("\033[33m[!] Enter gaz subscription type (23m or 23nm): \033[0m\n");
                        scanf("%s", &gaz_sub_type);
                        printf("\033[33m[!] Enter electricity contract kW: \033[0m\n");
                        scanf("%d", &contract_kw);
                        printf("\033[33m[!] Enter discount amount: \033[0m\n");
                        scanf("%f", &discount);
                        printf("\033[33m[!] Enter network contribution amount: \033[0m\n");
                        scanf("%f", &contribution);
                        printf("\033[33m[!] Enter REPE amount: \033[0m\n");
                        scanf("%f", &REPE);
                        printf("\033[33m[!] Enter RGPE amount: \033[0m\n");
                        scanf("%f", &RGPE);
                        printf("\033[33m[!] Enter other taxes and services total amount: \033[0m\n");
                        scanf("%f", &other_taxes_services);
						ElecGazCalc(new_index_elec, old_index_elec, new_index_gaz, old_index_gaz, elec_sub_type, gaz_sub_type, discount, other_taxes_services, REPE, RGPE, contract_kw, contribution, cl_id, TotalReport, &elec_id);
                        PrintTotalReport(TotalReport, &elec_id, &water_id, &intphone_id, cl_id);                        break;
					case 1:
                        printf("\033[33m[!] Enter client id: \033[0m\n");
                        scanf("%d", &cl_id);
                        if (ClientExists(cl_id)) {
                            if (ClientSubscriptionExists(cl_id, 1) == 0) {
                                printf("\033[31m[-] The client exists, but doesn't have a water subscription.\033[0m\n");
                                break;
                            }
                        }
                        else {
                            printf("\033[31m[-] Client does not exist.\033[0m\n");
                            break;
                        }
						int new_index_water, old_index_water, consumer_type;
                        printf("\033[33m[!] Enter water new index: \033[0m\n");
                        scanf("%d", &new_index_water);
                        printf("\033[33m[!] Enter water old index: \033[0m\n");
                        scanf("%d", &old_index_water);
                        printf("\033[33m[!] Enter consumer type (1 for domestic, 2 for commercial, 3 for industrial, 4 for institutional): \033[0m\n");
                        do {} while (scanf("%d", &consumer_type)==0 || consumer_type < 1 || consumer_type > 4);
                        WaterBillCalc(new_index_water, old_index_water, consumer_type, cl_id, TotalReport, &water_id);
                        PrintTotalReport(TotalReport, &elec_id, &water_id, &intphone_id, cl_id);                        break;
					case 2:
                   
                        printf("\033[33m[!] Enter client id: \033[0m\n");
                        scanf("%d", &cl_id);
                        if (ClientExists(cl_id)) {
                            if (ClientSubscriptionExists(cl_id, 2) == 0) {
                                printf("\033[31m[-] The client exists, but doesn't have an internet/phone subscription.\033[0m\n");
                                break;
                            }
                        }
                        else {
                            printf("\033[31m[-] Client does not exist.\033[0m\n");
                            break;
                        }
						char internet_type[20], phone_type[20];
						float connection_speed, internet_months, phone_months, local_minutes, international_minutes, favorite_minutes, same_type_minutes, month_sub=0;
						printf("\033[33m[!] Enter internet months: \033[0m\n");
                        scanf("%f", &internet_months);
						printf("\033[33m[!] Enter phone months amount (at least 1 month): \033[0m\n");
                        do{
                       }while(scanf("%f", &phone_months)==0 || phone_months < 1);
						printf("\033[33m[!] Enter call durations via local landline numbers (in min): \033[0m\n");
                        do {
                        } while (scanf("%f", &local_minutes) == 0 || local_minutes < 0);
						printf("\033[33m[!] Enter call durations via international numbers (in min): \033[0m\n");
                        do {
                        } while (scanf("%f", &international_minutes) == 0 || international_minutes < 0);
						printf("\033[33m[!] Enter call durations via favorite landline numbers (in min) : \033[0m\n");
                        do {
                        } while (scanf("%f", &favorite_minutes) == 0 || favorite_minutes < 0);
						printf("\033[33m[!] Enter call durations via cell-phones (in min): \033[0m\n");
                        do {
                        } while (scanf("%f", &same_type_minutes) == 0 || same_type_minutes < 0);
						GetClientColumnDB(cl_id, "internet_type", internet_type, NULL,"clients",1);
						GetClientColumnDB(cl_id, "fix_sub_type", phone_type,NULL,"clients",1);
                        GetClientColumnDB(cl_id, "internet_speed", NULL, &connection_speed,"clients",1);
                        IntPhoneCalc(cl_id, internet_type, connection_speed, internet_months, phone_type, phone_months, local_minutes, international_minutes, favorite_minutes, same_type_minutes, TotalReport, &intphone_id);     
                        PrintTotalReport(TotalReport, &elec_id, &water_id, &intphone_id, cl_id);                        break;
					default:
						printf("\033[31m[-] Invalid subscription type. Please try again.\033[0m\n");
					}
					// Calculate Bills
					break;
                case 0:
                    printf("\033[32m[+] Exiting...\033[0m\n");
                    return 0;
                default:
                printf("\033[31m[-] Invalid option. Please try again.\033[0m\n");
            }
        }
       return 0;
   }

