#include <stdio.h>
#include <time.h>

int error_flag =0;


float internet_fix(  int month_sub , int o_month , int o_year){


    typedef struct Date {
        int month;
        int year;
    } Date;
    time_t now = time(NULL);
    struct tm today = *localtime(&now); 

    Date d;
    d.month = today.tm_mon + 1;
    d.year = today.tm_year + 1900;
    
    

    if(d.year + 1 <= o_year){
        error_flag=1;
        return -1;

    }
    
    else if(d.year == o_year && d.month < o_month){
        error_flag=1;
        return -1;
    }
    
    
    
    else {
        
        

        if(((d.year - o_year)*12 + d.month - o_month)<month_sub){
            return -((d.year - o_year)*12 + d.month - o_month) + month_sub ;
        }
        else {
            return -1;
        }
    }
        

        
        
}

int main(){
    float k=internet_fix(1, 10, 2026);
    printf("%f", k);

}