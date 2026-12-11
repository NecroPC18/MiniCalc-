#define _CRT_SECURE_NO_WARNINGS
#include <time.h>
void GetDate(char* date_str) { //Returns the date in DD-MM-YYYY format, and saves it in the pointer passed to the function.
    time_t t = time(NULL);
    strftime(date_str, 11, "%d-%m-%Y", localtime(&t));
}
int GenerateId() { //Generate a 7 digits random id
    // First digit: 1 to 9 (so it is never 0 and always 7 digits)
    int id = (rand() % 9) + 1;
    // Remaining 6 digits: 0 to 9
    for (int i = 0; i < 6; i++) {
        id = (id * 10) + (rand() % 10);
    }
    return id;
}