//Anes is required to explain what he did, and state the layout required by rami to design the html bill template

#include<stdio.h>

// internet bill calculator

int main() {

	return 0;
}
void internetbillcalc() {
	int internet_price = 0;
	int choose_type = 0;    // type of internet , fiber or adsl 
	int connection_speed = 0;
	int months = 0;     // how much months the subsecription will last 
	int telephone_min = 0;   // minute of telephone usage
	int telephone_price = 0;  
    int totalprice = 0; 
	char sub_type[55];   // to save the subsectription type 
	scanf("%d", &choose_type);  // 1 for fiber ,2 for adsl
	if (choose_type == 1) {
		sub_type == "Fiber";      // save the subsecription type 
     while(connection_speed != 60 || 120 || 240 || 480 || 600 || 1000 || 1500){   // it must be one of those below so i addded a loop that cant exit intile the user enter a valid one 
printf("please enter a valid connection speed :");
scanf("%d" , &connection_speed);
	 }
		switch (connection_speed) {
		case1: (connection_speed == 60);
			internet_price = 2200 + 10;
			break;
		case2: (connection_speed == 120);
			internet_price = 2400 + 10;              
			break;
		case3:(connection_speed == 240);
			internet_price == 2600 + 10;
			break;
		case4:(connection_speed == 480);
			internet_price = 2800 + 10;
			break;
		case5:(connection_speed == 600);
			internet_price = 3000 + 10;
			break;
		case6:(connection_speed == 1000);
			internet_price = 3600 + 10;
			break;
		case7: (connection_speed == 1500);
			internet_price = 4200 + 10;
			break;
		}
	}
	else if (choose_type == 2) {
		sub_type == "adsl";                         // the other type of connection
		    while(connection_speed != 10 || 15 || 20 || 50 || 100 ){    // it must be one of those below so i addded a loop that cant exit intile the user enter a valid one 
printf("please enter a valid connection speed :");
scanf("%d" , &connection_speed);}

		switch (connection_speed) {
		caseA: (connection_speed == 10);
			internet_price = 1600 ;
			break;
		caseB: (connection_speed == 15);
			internet_price = 2000 ;
			break;
		caseC:(connection_speed == 20);
			internet_price == 2150 ;
			break;
		caseD:(connection_speed == 50);
			internet_price = 2350 ;
			break;
		caseE:(connection_speed == 100);
			internet_price = 2550 ;
			break;	
		}
	}
	while(months >= 1){
		printf("enter a valid month :");    // the month must be 1 month or higher 
		scanf("%d" , &months );
	}
    internet_price = internet_price*months;
	
while(telephone_min >= 1 ){                                // the usage must be 1 min or higher 
printf("Enter a vaild telephone usage minutes :");
scanf("%d" , &telephone_min);
}
telephone_price =(250 * months) + ( 8 * telephone_min);    // 250 monthly pay and 8da per min for the month.
	totalprice = internet_price + telephone_price + 16;  //16 حق الطباعة
}