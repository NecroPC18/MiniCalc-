#include <stdio.h>

#include <string.h>
#include <stdbool.h>

int error_flag =0;


int convers_sec(int hour , int min , int sec){
    return hour*3600 + min*60 + sec;
}


int phone_sub(int same_type_sec,int sec_favorite , int sec_local,int sec_global, char type_phone[]) {
    
    float price=0;
    if(strcmp(type_phone, "idoom fix 250")==0) {
        price=250+same_type_sec*3+sec_favorite*4+sec_local*8+sec_global*8*3.15;
    }
    else if(strcmp(type_phone, "idoom fix 500")==0) {
        price=250+sec_favorite*3+sec_local*5+sec_global*5*0.8*3.15;
    }
    else if(strcmp(type_phone, "idoom fix 750")==0) {
        
        price=250+sec_favorite*2+sec_local*3+sec_global*3*0.7*3.15;
    }
    else{
        error_flag=1;
        return -1;
    }
    return price;

}
int main(){
    

}