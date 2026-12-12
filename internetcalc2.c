
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
// internet bill calculator
void internet_bill_header(int* choose_type , char* subtype[10] , int* months , int* connection_speed , int* telephone_min) {
	printf("please enter the following information:\n");
	printf("1. Choose internet type (1 for fiber , 2 for adsl): \n");
	do { scanf("%d", choose_type); } while (*choose_type != 1 && *choose_type != 2);
	if (*choose_type == 1) {
		subtype[0] = "fiber";;
	}
	else if (*choose_type == 2) {
		subtype[0] = "adsl";;
	}
	printf("2. Enter the number of months: (it has to be more that 1 )\n");
	 do {scanf("%d", months);} while (*months < 1);
	printf("3. Enter the connection speed: \n fiber (60, 120, 240, 480, 600, 1000, 1500) \n adsl (10, 15, 20, 50, 100)\n");
    scanf("%d", connection_speed);
printf("4. Enter the number of telephone minutes: \n");
	do { scanf("%d", telephone_min); } while (*telephone_min < 0);
}
int internetbillcalc( int choose_type , int months ,int connection_speed , int telephone_min) {
	int internet_price = 0; 
	int telephone_price = 0;  
    int totalprice = 0; 
	if (choose_type == 1) { 
		switch (connection_speed) {    
		case 60: (connection_speed == 60);
			internet_price = 2200 + 10;
			break;
		case 120: (connection_speed == 120);
			internet_price = 2400 + 10;              
			break;
		case 240: (connection_speed == 240);
			internet_price = 2600 + 10;
			break;
		case 480: (connection_speed == 480);
			internet_price = 2800 + 10;
			break;
		case 600: (connection_speed == 600);
			internet_price = 3000 + 10;
			break;
		case 1000: (connection_speed == 1000);
			internet_price = 3600 + 10;
			break;
		case 1500: (connection_speed == 1500);
			internet_price = 4200 + 10;
			break;
		}
	}
	else if (choose_type == 2) { 
		switch (connection_speed) {                      
		case 10: (connection_speed == 10);
			internet_price = 1600 + 10 ;
			break;
		case 15: (connection_speed == 15);
			internet_price = 2000 + 10 ;
			break;
		case 20: (connection_speed == 20);
			internet_price = 2150 + 10 ;
			break;
		case 50: (connection_speed == 50);
			internet_price = 2350 + 10 ;
			break;
		case 100: (connection_speed == 100);
			internet_price = 2550 + 10 ;
			break;	
		}
	}
    internet_price = internet_price*months;
 telephone_price =(250 * months) + ( 8 * telephone_min);    // 250 monthly pay and 8da per min for the month.
totalprice = internet_price + telephone_price + 16;  //16 حق الطباعة
return totalprice;
}
int main() {
	int choose_type;
	int months;
	int connection_speed;
	int telephone_min;
	char* subtype[10];
	internet_bill_header(&choose_type, subtype, &months, &connection_speed, &telephone_min);
	int totalprice = internetbillcalc(choose_type, months, connection_speed, telephone_min);
	printf("the total price is: %d\n", totalprice);
	printf("the internet type is: %s\n", subtype[0]);
	return 0;
}

