#define _CRT_SECURE_NO_WARNINGS
#include <time.h>
void GetDate(char* date_str) { //Returns the date in DD-MM-YYYY format, and saves it in the pointer passed to the function.
    time_t t = time(NULL);
    strftime(date_str, 11, "%d-%m-%Y", localtime(&t));
}