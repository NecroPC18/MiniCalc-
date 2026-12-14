//Welcome to db operations files, where we can insert all sort of bills, customer data and retreive them as well
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <sqlite3.h>
#include <BillTypes.h>
#include <string.h>
sqlite3* db = NULL; //The main MiniCalc+ db pointer.
void SaveElecGazDB(ElecGazBill bill, int* TotalReport) { 
    sqlite3_stmt* stmt = NULL;
    int ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    //This block here opens the database.
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31mErrorCode: %d Cannot open database: %s\033[0m\n",ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }
    //This block here prepares the SQL query to insert the data into the elec_gaz_biils table
    const char* insert_sql = "INSERT INTO elec_gaz_bills ("
        "client_id, facture_id, new_elec_index, old_elec_index, "
        "new_gaz_index, old_gaz_index, t1_elec, t2_elec, t3_elec, t4_elec, "
        "t1_gaz, t2_gaz, t3_gaz, t4_gaz, redevance_ht, other, ht, "
        "total_tva9, total_tva19, total_tva, fixed_consump, "
        "habit_tax, contrib, repe, rgpe, ttc, delay, date, gaz_ht, elec_ht"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";
     ResultCode = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
    if ( ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31mErrorCode: %d Prepare failed: %s\033[0m\n",ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
    }
	char date_str[11]; // Buffer to hold the date string in DD-MM-YYYY format
    GetDate(date_str); // Get the current date in the required format
    //This block here replaces the placeholders in the SQL query with the actual values passed to the function.
    sqlite3_bind_int(stmt, 1, bill.client_id);
    sqlite3_bind_int(stmt, 2, bill.facture_id);
    sqlite3_bind_int(stmt, 3, bill.new_elec_index);
    sqlite3_bind_int(stmt, 4, bill.old_elec_index);
    sqlite3_bind_int(stmt, 5, bill.new_gaz_index);
    sqlite3_bind_int(stmt, 6, bill.old_gaz_index);
    sqlite3_bind_double(stmt, 7, bill.t1_elec);
    sqlite3_bind_double(stmt, 8, bill.t2_elec);
    sqlite3_bind_double(stmt, 9, bill.t3_elec);
    sqlite3_bind_double(stmt, 10, bill.t4_elec);
    sqlite3_bind_double(stmt, 11, bill.t1_gaz);
    sqlite3_bind_double(stmt, 12, bill.t2_gaz);
    sqlite3_bind_double(stmt, 13, bill.t3_gaz);
    sqlite3_bind_double(stmt, 14, bill.t4_gaz);
    sqlite3_bind_double(stmt, 15, bill.redevance_ht);
    sqlite3_bind_double(stmt, 16, bill.other);
    sqlite3_bind_double(stmt, 17, bill.ht);
    sqlite3_bind_double(stmt, 18, bill.total_tva9);
    sqlite3_bind_double(stmt, 19, bill.total_tva19);
    sqlite3_bind_double(stmt, 20, bill.total_tva);
    sqlite3_bind_double(stmt, 21, bill.fixed_consump);
    sqlite3_bind_double(stmt, 22, bill.habit_tax);
    sqlite3_bind_double(stmt, 23, bill.contrib);
    sqlite3_bind_double(stmt, 24, bill.repe);
    sqlite3_bind_double(stmt, 25, bill.rgpe);
    sqlite3_bind_double(stmt, 26, bill.ttc);
    sqlite3_bind_int(stmt, 27, bill.delay);
	sqlite3_bind_text(stmt, 28, date_str, -1, SQLITE_STATIC); // SQLITE_STATIC tells SQLite the string remains valid until the query finishes
    sqlite3_bind_double(stmt, 29, bill.gaz_ht);
    sqlite3_bind_double(stmt, 30, bill.elec_ht);
    ResultCode = sqlite3_step(stmt); //Here, we execute the command into the sqlite3 engine and check for errors
    if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31mErrorCode: %d ElecGaz bill info insert failed: %s\033[0m\n",ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    //Close the connection.
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    printf("\033[32m[+]Electricity and Gas Bill was saved successfully in the database under the id: %d.\033[0m\n", bill.facture_id);
    (*TotalReport) += 1; // Increment the total report counter for each successful electricity and gas bill insertion
}
void SaveWaterDB(WaterBill bill, int* TotalReport) {
    sqlite3_stmt* stmt = NULL;
    int ResultCode;
    ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    char date_str[11]; // variable to hold the date string in DD-MM-YYYY format
    GetDate(date_str); // Get the current date DD-MM-YYYY format.
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
 
    }
    const char* insert_sql = "INSERT INTO water_bills ("
        "client_id, facture_id, new_index, old_index, consumption, "
        "t1_w, t2_w, t3_w, t4_w, "
        "t1_s, t2_s, t3_s, t4_s, "
        "water_cost, sanitation_cost, ht, "
        "management_fee, quality_fee, economy_fee, "
        "fixed_sanitation_fee, fixed_water_fee, "
        "total_taxes, ttc, tva, date"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    ResultCode = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    // Bind values to placeholders
    sqlite3_bind_int(stmt, 1, bill.client_id);
    sqlite3_bind_int(stmt, 2, bill.facture_id);
    sqlite3_bind_int(stmt, 3, bill.new_water_index);
    sqlite3_bind_int(stmt, 4, bill.old_water_index);
    sqlite3_bind_int(stmt, 5, bill.consumption);
    sqlite3_bind_double(stmt, 6, bill.t1_w);
    sqlite3_bind_double(stmt, 7, bill.t2_w);
    sqlite3_bind_double(stmt, 8, bill.t3_w);
    sqlite3_bind_double(stmt, 9, bill.t4_w);
    sqlite3_bind_double(stmt, 10, bill.t1_s);
    sqlite3_bind_double(stmt, 11, bill.t2_s);
    sqlite3_bind_double(stmt, 12, bill.t3_s);
    sqlite3_bind_double(stmt, 13, bill.t4_s);
    sqlite3_bind_double(stmt, 14, bill.water_cost);
    sqlite3_bind_double(stmt, 15, bill.sanitation_cost);
    sqlite3_bind_double(stmt, 16, bill.ht);
    sqlite3_bind_double(stmt, 17, bill.management_fee);
    sqlite3_bind_double(stmt, 18, bill.water_quality_fee);
    sqlite3_bind_double(stmt, 19, bill.water_economy_fee);
    sqlite3_bind_double(stmt, 20, bill.fixed_sanitation_fee);
    sqlite3_bind_double(stmt, 21, bill.fixed_water_fee);
    sqlite3_bind_double(stmt, 22, bill.fixed_sanitation_fee+ bill.fixed_water_fee+ bill.water_economy_fee+ bill.water_quality_fee + bill.management_fee);
    sqlite3_bind_double(stmt, 23, bill.ttc);
    sqlite3_bind_double(stmt, 24, bill.tva9);
	sqlite3_bind_text(stmt, 25, date_str, -1, SQLITE_STATIC); // SQLITE_STATIC tells SQLite the string remains valid until the query finishes
    // Execute statement
    ResultCode = sqlite3_step(stmt);
    if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Water bill info insert failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    // Clean up and return success
    sqlite3_finalize(stmt);
    sqlite3_close(db);
	printf("\033[32m[+] Water bill was saved successfully in the database under the id: %d.\033[0m\n", bill.facture_id);
    (*TotalReport) += 1; // Increment the total report counter for each successful water bill insertion
}
//Save internet bill to the database
void SaveIntPhoneDB(InternetPhoneBill bill, int* TotalReport) {
	int bill_id = GenerateId(); // Generate a random 7-digit id for the bill
    sqlite3_stmt* stmt = NULL;
    int ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        if (db != NULL) {
            sqlite3_close(db);
        }
        return;
    }

    const char* insert_sql = "INSERT INTO int_phone_bills ("
        "internet_type, connection_speed, internet_months, "
        "phone_type, phone_months, local_minutes, international_minutes, "
        "favorite_minutes, same_type_minutes, internet_price, phone_price, "
        "internet_tva, phone_tva, total_price, total_price_tva, "
        "facture_id, client_id"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    ResultCode = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }

    sqlite3_bind_text(stmt, 1, bill.internet_type, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, bill.connection_speed);
    sqlite3_bind_int(stmt, 3, bill.internet_months);
    sqlite3_bind_text(stmt, 4, bill.phone_type, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, bill.phone_months);
    sqlite3_bind_int(stmt, 6, bill.local_minutes);
    sqlite3_bind_int(stmt, 7, bill.international_minutes);
    sqlite3_bind_int(stmt, 8, bill.favorite_minutes);
    sqlite3_bind_int(stmt, 9, bill.same_type_minutes);
    sqlite3_bind_int(stmt, 10, bill.internet_price);
    sqlite3_bind_int(stmt, 11, bill.phone_price);
    sqlite3_bind_int(stmt, 12, bill.internet_tva);
    sqlite3_bind_int(stmt, 13, bill.phone_tva);
    sqlite3_bind_int(stmt, 14, bill.total_price);
    sqlite3_bind_int(stmt, 15, bill.total_price_tva);
    sqlite3_bind_int(stmt, 16, bill.facture_id);
    sqlite3_bind_int(stmt, 17, bill.client_id);

    ResultCode = sqlite3_step(stmt);
    if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Internet/phone bill info insert failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    printf("\033[32m[+] Internet/phone bill was saved successfully in the database under the id: %d.\033[0m\n", bill.facture_id);
    (*TotalReport) += 1;
}

// Implementation for inserting client into the database
void InsertClient(Client cl)
{
    sqlite3_stmt* stmt = NULL;
    int ResultCode, cl_id;
    // Open the SQLite database
    ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }
    const char* insert_sql = "INSERT INTO clients ("
        "name, family_name, id, elec_counter_id, gaz_counter_id, water_counter_id, fix_number, email,fix_sub_type,internet_speed,internet_type"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";
    ResultCode = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
	cl_id = GenerateId(); // Generate a random 7-digit id for the client
    sqlite3_bind_text(stmt, 1, cl.name, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, cl.family_name, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 3, cl_id);
    sqlite3_bind_int(stmt, 4, cl.elec_counter_id);
    sqlite3_bind_int(stmt, 5, cl.gaz_counter_id);
    sqlite3_bind_int(stmt, 6, cl.water_counter_id );
    sqlite3_bind_int(stmt, 7, cl.fix_number);
    sqlite3_bind_text(stmt, 8, cl.email, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 9, cl.fix_sub_type, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 10, cl.internet_speed);
    sqlite3_bind_text(stmt, 11, cl.internet_type, -1, SQLITE_STATIC);
    // Execute query
    ResultCode = sqlite3_step(stmt);
    if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Client info insert failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    // Clean up and return if there was a success or not.
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    printf("\033[32m[+] Client was saved successfully in the database under the id: %d.\033[0m\n", cl_id);
}
//This is for deleting a client from the db with all associated bills.
void DeleteClientDB(int client_id) {
    sqlite3_stmt* stmt = NULL;
	int ResultCode = sqlite3_open("MiniCalcDb+.db", &db); //Open the database connection
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        if (db != NULL) {
            sqlite3_close(db);
        }
        return;
    }

    const char* queries[4] = {
        "DELETE FROM water_bills WHERE client_id = ?;",
        "DELETE FROM elec_gaz_bills WHERE client_id = ?;",
        "DELETE FROM int_phone_bills WHERE client_id = ?;",
        "DELETE FROM clients WHERE id = ?;"
    };

	for (int i = 0; i < 4; i++) { // This loop iterates through the queries array and executes each query to delete the associated bills and client record.
        ResultCode = sqlite3_prepare_v2(db, queries[i], -1, &stmt, NULL);
        if (ResultCode != SQLITE_OK) {
            fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return;
        }

        sqlite3_bind_int(stmt, 1, client_id);
        ResultCode = sqlite3_step(stmt);
        if (ResultCode != SQLITE_DONE) {
            fprintf(stderr, "\033[31m[-] ErrorCode: %d Delete failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return;
        }
        if (i == 3 && sqlite3_changes(db) == 0) {
            printf("\033[31m[-] No client found with id %d\033[0m\n", client_id);
            sqlite3_finalize(stmt);
            sqlite3_close(db);
            return;
        }

        sqlite3_finalize(stmt);
        stmt = NULL;
    }

    sqlite3_close(db);
    printf("\033[32m[+] Client with id %d and all associated bills were deleted successfully.\033[0m\n", client_id);
}

//Modify related client info in the db.
void UpdateClientDB(Client modified_cl) {
    sqlite3_stmt* stmt = NULL;
    int ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }
    const char* sql = "UPDATE clients SET "
        "name = COALESCE(?, name), "
        "family_name = COALESCE(?, family_name), "
        "elec_counter_id = COALESCE(?, elec_counter_id), "
        "gaz_counter_id = COALESCE(?, gaz_counter_id), "
        "water_counter_id = COALESCE(?, water_counter_id), "
        "email = COALESCE(?, email), "
        "fix_number = COALESCE(?, fix_number), "
        "fix_sub_type = COALESCE(?, fix_sub_type), "
        "internet_type = COALESCE(?, internet_type), "
        "internet_speed = COALESCE(?, internet_speed) "
        "WHERE id = ?;";
    ResultCode = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_close(db);
        return;
    }
    if (modified_cl.name != NULL && modified_cl.name[0] != '\0')
        sqlite3_bind_text(stmt, 1, modified_cl.name, -1, SQLITE_TRANSIENT);
    else
        sqlite3_bind_null(stmt, 1);
    if (modified_cl.family_name != NULL && modified_cl.family_name[0] != '\0')
        sqlite3_bind_text(stmt, 2, modified_cl.family_name, -1, SQLITE_TRANSIENT);
    else
        sqlite3_bind_null(stmt, 2);
    if (modified_cl.elec_counter_id > 0)
        sqlite3_bind_int(stmt, 3, modified_cl.elec_counter_id);
    else
        sqlite3_bind_null(stmt, 3);
    if (modified_cl.gaz_counter_id > 0)
        sqlite3_bind_int(stmt, 4, modified_cl.gaz_counter_id);
    else
        sqlite3_bind_null(stmt, 4);
    if (modified_cl.water_counter_id > 0)
        sqlite3_bind_int(stmt, 5, modified_cl.water_counter_id);
    else
        sqlite3_bind_null(stmt, 5);
    if (modified_cl.email != NULL && modified_cl.email[0] != '\0')
        sqlite3_bind_text(stmt, 6, modified_cl.email, -1, SQLITE_TRANSIENT);
    else
        sqlite3_bind_null(stmt, 6);
    if (modified_cl.fix_number > 0)
        sqlite3_bind_int(stmt, 7, modified_cl.fix_number);
    else
        sqlite3_bind_null(stmt, 7);
    if (modified_cl.fix_sub_type != NULL && modified_cl.fix_sub_type[0] != '\0')
        sqlite3_bind_text(stmt, 8, modified_cl.fix_sub_type, -1, SQLITE_TRANSIENT);
    else
        sqlite3_bind_null(stmt, 8);
    if (modified_cl.internet_type != NULL && modified_cl.internet_type[0] != '\0')
        sqlite3_bind_text(stmt, 9, modified_cl.internet_type, -1, SQLITE_TRANSIENT);
    else
        sqlite3_bind_null(stmt, 9);
    if (modified_cl.internet_speed > 0)
        sqlite3_bind_int(stmt, 10, modified_cl.internet_speed);
    else
        sqlite3_bind_null(stmt, 10);
    sqlite3_bind_int(stmt, 11, modified_cl.id);
    ResultCode = sqlite3_step(stmt);
    if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31mErrorCode: %d Update failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }
    if (sqlite3_changes(db) == 0) {
        printf("\033[31m[-] No client found with id %d\033[0m\n", modified_cl.id);
    }
    else {
        printf("\033[32m[+] Client with id %d was updated successfully.\033[0m\n", modified_cl.id);
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

void SearchBills(int client_id, int bill_type, char* date) {
    sqlite3_open("MiniCalcDb+.db", &db);
    sqlite3_stmt* stmt = NULL;
    const char* sql = "";
	switch (bill_type) { //Modify the Query based on the bill type, 0 for ElecGazBill, 1 for WaterBill, 2 for InternetBill
    case 0: //ElecGazBill
        sql = "SELECT facture_id, client_id, date, ttc FROM elec_gaz_bills WHERE client_id = ? AND date = ?;";
        break;
    case 1: //WaterBill
        sql = "SELECT facture_id, client_id, date, ttc FROM water_bills WHERE client_id = ? AND date = ?;";
        break;
    case 2: //InternetBill
        sql = "SELECT facture_id, client_id, date, ttc FROM int_phone_bills WHERE client_id = ? AND date = ?;";
        break;   
    }
   int ResultCode = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL); //Build the SQLQuery (The SQL job)
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31mErrorCode: %d Failed to prepare data: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, client_id); //Replace placeholders with real parameters(index starts from 1).
    // SQLITE_STATIC tells Sqlite the string remains valid until the query finishes
    sqlite3_bind_text(stmt, 2, date, -1, SQLITE_STATIC);
    int counter = 0;
    while ((ResultCode = sqlite3_step(stmt)) == SQLITE_ROW) { //Loop throgh the results and print them in a user friendly way.
        int id = sqlite3_column_int(stmt, 0);
        int c_id = sqlite3_column_int(stmt, 1);
        const unsigned char* date = sqlite3_column_text(stmt, 2);
        double ttc = sqlite3_column_double(stmt, 3);
		printf("\033[34m[%d] Bill ID: %d | Client: %d | Date: %s | Amount: %.2f\033[0m\n", counter++, id, c_id, date, ttc);
    }	
    if (ResultCode != SQLITE_DONE) { //Check if the SQL operation was successful or not.
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Execution of the sql command failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt); //Close up the connection to DB
    sqlite3_close(db);
    printf("\033[32m[+] Found bills for client %d: %d\033[0m\n",client_id,counter);
}
int ClientExists(int client_id) {
    sqlite3_open("MiniCalcDb+.db", &db);
    sqlite3_stmt* stmt = NULL;
    const char* sql = "SELECT 1 FROM clients WHERE id = ? LIMIT 1;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] DB prepare failed: %s\033[0m\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return -1;
    }
    sqlite3_bind_int(stmt, 1, client_id); //replace the id using safe functions to prevent SQL Injection.
    int ResultCode = sqlite3_step(stmt);
    int exists = 0;
    if (ResultCode == SQLITE_ROW) {
        exists = 1; // A client with this id has been found.
    }
    else if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31m[-] Checking if the client exists failed: %s\033[0m\n", sqlite3_errmsg(db));
        exists = -1;
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return exists;
}
//Check if a client has a specific subscription type. 0 for electricity and gaz, 1 for water, 2 for internet.
int ClientSubscriptionExists( int client_id, int subscription_type) {
    sqlite3_open("MiniCalcDb+.db", &db); //Intialize db.
    sqlite3_stmt* stmt = NULL;
    const char* sql = "SELECT elec_counter_id, gaz_counter_id, water_counter_id, fix_number "
        "FROM clients WHERE id = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] DB prepare failed: %s\033[0m\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(stmt, 1, client_id);
    int exists = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        if (subscription_type == 0) {
            if (sqlite3_column_type(stmt, 0) != SQLITE_NULL && sqlite3_column_type(stmt, 1) != SQLITE_NULL) {    
                exists = 1;
            }
        }
        else if (subscription_type == 1) {
            if (sqlite3_column_type(stmt, 2) != SQLITE_NULL) {
                exists = 1;
            }
        }
        else if (subscription_type == 2) {
            if (sqlite3_column_int(stmt, 3) > 0) {
                exists = 1;
            }
        }
    }
	sqlite3_finalize(stmt); //Close the db connection.
    return exists;
}
void GetMailById(int client_id, char* email) {
    sqlite3_open("MiniCalcDb+.db", &db);
    sqlite3_stmt* stmt = NULL;
    const char* sql = "SELECT email FROM clients WHERE id = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] DB prepare failed: %s\033[0m\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, client_id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        strcpy(email, sqlite3_column_text(stmt, 0));
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
}
void GetClientColumnDB(int specific_id, const char* column, char* out_txt, float* out_float, const char* table_name, int UseClientId) {
    sqlite3_stmt* stmt = NULL;
    char sql[256];

    if (out_txt != NULL) {
        out_txt[0] = '\0';
    }
    if (out_float != NULL) {
        *out_float = 0.0f;
    }

    int ResultCode = sqlite3_open("MiniCalcDb+.db", &db);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Cannot open database: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        if (db != NULL) {
            sqlite3_close(db);
        }
        return;
    }

    if (UseClientId) {
        snprintf(sql, sizeof(sql), "SELECT %s FROM clients WHERE id = ?;", column);
    }
    else {
        snprintf(sql, sizeof(sql), "SELECT %s FROM %s WHERE facture_id = ?;", column, table_name);
    }

    ResultCode = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (ResultCode != SQLITE_OK) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Prepare failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return;
    }

    sqlite3_bind_int(stmt, 1, specific_id);

    ResultCode = sqlite3_step(stmt);
    if (ResultCode == SQLITE_ROW) {
        int col_type = sqlite3_column_type(stmt, 0);
        if (col_type == SQLITE_INTEGER) {
            if (out_float != NULL) {
                *out_float = (float)sqlite3_column_int(stmt, 0);
            }
        }
        else if (col_type == SQLITE_FLOAT) {
            if (out_float != NULL) {
                *out_float = (float)sqlite3_column_double(stmt, 0);
            }
        }
        else if (col_type == SQLITE_TEXT) {
            const unsigned char* txt = sqlite3_column_text(stmt, 0);
            if (out_txt != NULL && txt != NULL) {
                strcpy(out_txt, (const char*)txt);
            }
        }
        else if (col_type == SQLITE_NULL) {
            if (out_float != NULL) {
                *out_float = -1.0f;
            }
        }
    }
    else if (ResultCode != SQLITE_DONE) {
        fprintf(stderr, "\033[31m[-] ErrorCode: %d Query failed: %s\033[0m\n", ResultCode, sqlite3_errmsg(db));
    }
    else {
        printf("\033[31m[-] No data found with id %d\033[0m\n", specific_id);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}