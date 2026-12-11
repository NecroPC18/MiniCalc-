#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

int error_flag =0;


float internet_fix(int month_add,int month_sub , int *o_month, int *o_year) {
    float month_stealing=0;
    typedef struct Date {
        int month;
        int year;
    } Date;
    time_t now = time(NULL);
    struct tm today = *localtime(&now); 

    Date d;
    d.month = today.tm_mon + 1;
    d.year = today.tm_year + 1900;

    

    
    
    

    if(d.year + 1 <= *o_year){
        error_flag=1;
        month_stealing = -1;
        return -1;

    }
    
    else if(d.year == *o_year && d.month < *o_month){
        error_flag=1;
        month_stealing = -1;
        return -1;
    }
    
    
    
    else {
        
        

        if(((d.year - *o_year)*12 + d.month - *o_month)< month_sub){
            month_stealing=-((d.year - *o_year)*12 + d.month - *o_month) + month_sub ;
        }
        else {
            month_stealing = 0;
            
        }


    }
    *o_month = d.month;
    *o_year = d.year;
    return month_add + month_stealing;
        

        
}









int main(){
    

    
    int amount_add=0;
    bool add=false;
    int month_sub=0;
    printf("do you want to add a new user 1 or 0 \n");
    scanf("%bool" ,&add);
    if (add==true){
        printf("enter the amount of users you want to add \n");
        scanf("%d" ,&amount_add);

    }
    else{
        amount_add=0;
    }


    int old_month=1;
    int old_year=2026;
    month_sub=internet_fix(amount_add,month_sub, &old_month, &old_year);
    printf("%f", month_sub);

}