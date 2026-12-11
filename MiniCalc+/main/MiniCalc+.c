#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <BillTypes.h>
#include <db_operations.h>

int show_menu(void) {
    int choice = 0;
    printf("\033[36m+--------------------------------------+\033[0m\n");
    printf("\033[36m|\033[0m        \033[1;33mMINICALC+ MAIN MENUE\033[0m          \033[36m|\033[0m\n");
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
                    printf("\033[33m[!] Enter the Electricity counter id: (integers only)\033[0m\n");
                    scanf("%d", &cl.elec_counter_id);
                    printf("\033[33m[!] Enter the Gaz counter id: (integers only)\033[0m\n");
                    scanf("%d", &cl.gaz_counter_id);
                    printf("\033[33m[!] Enter the Water counter id: (integers only)\033[0m\n");
                    scanf("%d", &cl.water_counter_id);
                    printf("\033[33m[!] Does the client have an internet subscription? (1 for yes, 0 for no):\033[0m\n");
                    do {
                    //Force the user to enter 0 or 1 only.
					} while (scanf("%d", &cl.internet_subscription) != 1 || (cl.internet_subscription != 0 && cl.internet_subscription != 1));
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
                    printf("\033[33m[!] Enter the client id: (integers only)\033[0m\n");
                    scanf("%d", &cl_id);             
                    if (ClientExists(cl_id) != 1){  //Check if the client exists or not.
                        fprintf(stderr, "\033[31m[-] Cannot find the requested client %d\033[0m\n", cl_id);
                    }
                    else{
                        cl.id = cl_id;
                        while (getchar() != '\n'); // Clear leftover newline from previous scanf (e.g., when reading cl_id)
                        printf("\033[33m[!] Enter the client name: (leave blank to keep current)\033[0m\n");
                        fgets(cl.name, sizeof(cl.name), stdin);
                        cl.name[strcspn(cl.name, "\n")] = '\0';
                        if (cl.name[0] == ' ') cl.name[0] = '\0'; // Treat spaces as empty
                       
                        printf("\033[33m[!] Enter the client family name: (leave blank to keep current)\033[0m\n");
                        fgets(cl.family_name, sizeof(cl.family_name), stdin);
                        cl.family_name[strcspn(cl.family_name, "\n")] = '\0';
                        if (cl.family_name[0] == ' ') cl.family_name[0] = '\0'; // Treat spaces as empty
                       
                        printf("\033[33m[!] Enter the Electricity counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                        scanf("%d", &cl.elec_counter_id);
                        printf("\033[33m[!] Enter the Gaz counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                        scanf("%d", &cl.gaz_counter_id);
                        printf("\033[33m[!] Enter the Water counter id: (integers only) (Enter negative number to skip)\033[0m\n");
                        scanf("%d", &cl.water_counter_id);
                        printf("\033[33m[!] Does the client have an internet subscription? (1 for yes, 0 for no, -1 no changes):\033[0m\n");
                        while (scanf("%d", &cl.internet_subscription) != 1 ||
                            (cl.internet_subscription != 0 && cl.internet_subscription != 1 && cl.internet_subscription != -1)) {
                            while (getchar() != '\n'); // Clear bad input (like letters) to prevent infinite loop
                        }
                        UpdateClientDB(cl);
                    }
                    break;
                case 4:
                    // Check Client Subscriptions
                    break;
                case 5:
                    // Search Bills
                    break;
				case 6:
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

