typedef struct {
	int client_id;
	int facture_id;
    char internet_type[50];
    int connection_speed;
    int internet_months;
    char phone_type[50];
    int phone_months;
    int local_minutes;
    int international_minutes;
    int favorite_minutes;
    int same_type_minutes;
    int internet_price;
    int phone_price;
    int internet_tva;
    int phone_tva;
    int total_price;
    int total_price_tva;
} InternetPhoneBill;








void IntPhoneCalc(int client_id, char internet_type[], int connection_speed, int internet_months, const char phone_type[], int phone_months, int local_minutes, int international_minutes, int favorite_minutes, int same_type_minutes) {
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
            net_rate = 0;
            break;
        }
    }
    else if (strcmp(internet_type, "adsl") == 0) {
        switch (connection_speed) {
        case 10:  net_rate = 1600; break;
        case 15:  net_rate = 2000; break;
        case 20:  net_rate = 2150; break;
        case 50:  net_rate = 2350; break;
        case 100: net_rate = 2550; break;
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
	SaveIntPhoneDB(g_bill);
    printf("\033[34m[?]Do you want to send the bill over mail? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        char* html_content = build_int_phone_bill_html(&g_bill); //Build the html content for the bill.
        char email[100] = "";
        GetMailById(client_id, email); //Get the uuser email address   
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
        free(html_content); //To free up memory.  
    }
    printf("\033[34m[?]Do you want to save the bill as an html file? (y/n):\033[0m");
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y') {
        if (choice == 'y' || choice == 'Y') {
            printf("\033[34m[?] Choose 'e' for English, 'a' for Arabic::\033[0m");
            scanf(" %c", &choice);
            if (choice == 'e') {
                print_internet_phone_en(g_bill); // Call the function to save the bill as an HTML file
            }
            else {
                print_internet_phone_ar(g_bill); // Call the function to save the bill as an HTML file
            }
        }
        // Call the email function to send the bill to the client
    }
}