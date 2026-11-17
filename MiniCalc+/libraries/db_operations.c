#include <stdio.h>
#include <sqlite3.h>
//Welcome to db operations files, where we can insert all sort of bills, customer data and retreive them as well
int SaveElecGazDB(int client_id, int facture_id, int new_elec_index, int old_elec_index, int new_gaz_index, int old_gaz_index, float t1_elec, float t2_elec, float t3_elec, float t4_elec, float t1_gaz, float t2_gaz, float t3_gaz, float t4_gaz, float fixed_ht, float other, float ht, float total_tva9, float total_tva19, float total_tva, float fixed_consump, float habit_tax, float contrib, float repe, float rgpe, float ttc, int delay) {
    sqlite3* db = NULL;
    sqlite3_stmt* stmt = NULL;
    int rc;
    //This block here opens the database.
    rc = sqlite3_open("MiniCalcDb+.db", &db);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return rc;
    }

    //This block here prepares the SQL query to insert the data into the elec_gaz_biils table
    const char* insert_sql = "INSERT INTO elec_gaz_bills ("
        "client_id, facture_id, new_elec_index, old_elec_index, "
        "new_gaz_index, old_gaz_index, t1_elec, t2_elec, t3_elec, t4_elec, "
        "t1_gaz, t2_gaz, t3_gaz, t4_gaz, fixed_ht, other, ht, "
        "total_tva9, total_tva19, total_tva, fixed_consump, "
        "habit_tax, contrib, repe, rgpe, ttc, delay"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    rc = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Prepare failed: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return rc;
    }

    //This block here replaces the placeholders in the SQL query with the actual values passed to the function.
    sqlite3_bind_int(stmt, 1, client_id);
    sqlite3_bind_int(stmt, 2, facture_id);
    sqlite3_bind_int(stmt, 3, new_elec_index);
    sqlite3_bind_int(stmt, 4, old_elec_index);
    sqlite3_bind_int(stmt, 5, new_gaz_index);
    sqlite3_bind_int(stmt, 6, old_gaz_index);
    sqlite3_bind_double(stmt, 7, t1_elec);
    sqlite3_bind_double(stmt, 8, t2_elec);
    sqlite3_bind_double(stmt, 9, t3_elec);
    sqlite3_bind_double(stmt, 10, t4_elec);
    sqlite3_bind_double(stmt, 11, t1_gaz);
    sqlite3_bind_double(stmt, 12, t2_gaz);
    sqlite3_bind_double(stmt, 13, t3_gaz);
    sqlite3_bind_double(stmt, 14, t4_gaz);
    sqlite3_bind_double(stmt, 15, fixed_ht);
    sqlite3_bind_double(stmt, 16, other);
    sqlite3_bind_double(stmt, 17, ht);
    sqlite3_bind_double(stmt, 18, total_tva9);
    sqlite3_bind_double(stmt, 19, total_tva19);
    sqlite3_bind_double(stmt, 20, total_tva);
    sqlite3_bind_double(stmt, 21, fixed_consump);
    sqlite3_bind_double(stmt, 22, habit_tax);
    sqlite3_bind_double(stmt, 23, contrib);
    sqlite3_bind_double(stmt, 24, repe);
    sqlite3_bind_double(stmt, 25, rgpe);
    sqlite3_bind_double(stmt, 26, ttc);
    sqlite3_bind_int(stmt, 27, delay);

    //Here, we execute the command into the sqlite3 engine, and check for errors
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Insert failed: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return rc;
    }

    //Close the connection and return the status code "SQLITE_OK".
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return SQLITE_OK;
}
