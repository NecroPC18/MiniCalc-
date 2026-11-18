#include <stdio.h>
#include <time.h>
int new_user ;


int error_flag =0;


//declaration des variables 
float elec_old;
float elec_new;
float gaz_old;
float gaz_new;
float elec_prix;
float gaz_prix;
float elec_fixed_tva;
float gaz_fixed_tva;
float elec_tva;
float gaz_tva;
float water_old;
float water_new;
float water_prix;
float water_fixed_tva;
float water_tva;
string internet_type;
string internet_cat;
float speed;
float int_old;
float int_new;
int month_subscribtion; 
int o_month ;
int o_year ;
float PMD ;
float still;
float giga_reserve;









int main() {
    const float pcs ;
    elec_prix=elec(remaining( elec_old, elec_new));
    gaz_prix=gaz(remaining( gaz_old, gaz_new)*pcs);
    gaz_fixed_tva=
    elec_fixed_tva=fixed_tva(PMD);
    water_prix=water(remaining( water_old, water_new));
    if (internet_type=="adsl") {
        still= internet_fix(speed ,month_subscribtion, o_month , o_year);
    }
    else if (internet_type=="sim") {
        still=interne_4g(internet_cat ,remaining(int_old, int_new));
    
    }

    printf("are you a new user 1 or 0 \n");
    scanf("%d" ,&new_user);
    return 0;
}











int check_acc(int ne_user){
    if (ne_user==1){
        GetLogin();
    }
    else if (ne_user==0){
        printf("enter your username and password \n");
        scanf("%s %s" , username , password);
    }
    else{
        error_flag=1;
    }
    
    
}


float time(){
    


	return 0;
}




void check_index(float remin){
    if (remin<0){
        error_flag=1;
    }
}




float remaining( float old_index , float new_index){


    return new_index - old_index;


}




float price(float remaning ,const float x1 ,const float x2 ,const float x3, const float y1 , const float y2 , const float y3 ,const float y4 ){
    if (remaning>=0){
        if (remaning<=x1) {
            return remaning*y1;
        
        }
        else if (remaning<x2) {
            return x1*y1 + (remaning-x1)*y2;
        }
        else if (remaning<x3) {
            return x1*y1 + (x2-x1) *y2 + (remaning-x2)*y3;
        }
        else{
            return x1*y1 + (x2-x1)*y2 + (x3-x2)*y3 + (remaning-x3)*y4;
        }

    }
    
    
}

float fixed_tva(float pmd){
    const int num_month;
    
    return 4.37 * pmd * num_month;
} 

float tva(){

}






float elec(float elec_remaning){
    check_index(elec_remaning);
    if(error_flag==0){
        const float use_elec1;
        const float use_elec2;
        const float use_elec3;
        const float price_elec_unit1;
            
        const float price_elec_unit2 ;
        const float price_elec_unit3;
        const float price_elec_unit4;
        
        float elec_price=price(elec_remaning , use_elec1,use_elec2 ,use_elec3 , price_elec_unit1 , price_elec_unit2 , price_elec_unit3 ,price_elec_unit4 );
        
        return elec_price;
    }


	
}

float gaz(float gaz_remaning){
    check_index(gaz_remaning);
    if(error_flag==0){
        const float use_gaz1;
        const float use_gaz2;
        const float use_gaz3;
        const float price_gaz_unit1;
            
        const float price_gaz_unit2 ;
        const float price_gaz_unit3;
        const float price_gaz_unit4;
        
        
        float gaz_price=price(gaz_remaning , use_gaz1,use_gaz2 ,use_gaz3 , price_gaz_unit1 , price_gaz_unit2 , price_gaz_unit3 ,price_gaz_unit4 );
        
        return gaz_price ;
    }


	
}







float water(float water_remaning){
    
    check_index(water_remaning);
    if(error_flag==0){
        const float use_water1;
        const float use_water2;
        const float use_water3;
        const float price_water_unit1;
            
        const float price_water_unit2;
        const float price_water_unit3;
        const float price_water_unit4;
        
        
        float water_price=price(water_remaning , use_water1,use_water2 ,use_water3 , price_water_unit1 , price_water_unit2 , price_water_unit3 ,price_water_unit4 );
        
        return water_price ;
    }


	




    
}




float internet_fix(   float mbps , int month_sub , int o_mon , int o_year){


    def struct{
        
        int month;
        int year;
    } old_time;
    time_t now = time(NULL);
    struct tm date = *localtime(&now);

    printf("%02d/%02d/%d\n",
           date.tm_mday,
           date.tm_mon + 1,
           date.tm_year + 1900);
    

    if(date.tm.year + 1 < old_time.year){
        error_flag=1;

    }
    else {
        
        if (date.tm_mon + 1 - old_time.month>0) {

            if(((date.tm_year + 1900 - old_time.year)*12 + date.tm_mon + 1 - old_time.month)>month_sub){
                return ((date.tm_year + 1900 - old_time.year)*12 + date.tm_mon + 1 - old_time.month) - month_sub ;
            }
            else {
                return 0;
            }
        }
        else{



             if(((date.tm_year + 1900 - old_time.year)*12 + 12+ date.tm_mon + 1 - old_time.month)>month_sub){
                return ((date.tm_year + 1900 - old_time.year)*12 + 12+ date.tm_mon + 1 - old_time.month -month_sub);
            }
            else {
                return 0;
            }

            
        }

        
        
    }

    
    

    
    



    return 0;
}





float interne_4g(string category_internet ,float med){
    if (med<0) {
        error_flag=1;
    }
    else {
        
        if (category_internet=="modem 4G") {
            
        }
    
        else if(category_internet=="mobilis"){

        }
        else if (category_internet=="oredo") {
        
        }
        else if (category_internet=="jezzy") {
        
        }
        else {
            error_flag=1;
        }
    }
    

}







float phone(){
    if (m1<= phone_const_time*60) {
        return phone_const_price;

    
    }
    else{
        tar = phone_const_price + (m1 - phone_const_time*60)*30/60;
        
    }
    



    return 0;
}
