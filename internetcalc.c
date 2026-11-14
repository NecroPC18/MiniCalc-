#include<stdio.h>
#include<math.h>
#include<stdbool.h>
// internet bill calculator

int main() {

	return 0;
}
void internetbillcalc(char sub_type[5], float totalprice) {

	int choose_type;
	int connection_speed;
	float gigs;
	bool fixopt;
	int minfixusage;
	int fixprice = 0;

	scanf("%d", &choose_type);  // 1 for fiber ,2 for adsl , 3 for 5g

	if (choose_type == 1) {
		sub_type = "Fiber";       // for output porposes so the user can check the connection type he has
		switch (connection_speed) {
		case1: (connection_speed == 60);
			totalprice = 2200 + 10;
			break;
		case2: (connection_speed == 120);
			totalprice = 2400 + 10;              // here i am calculating the connection price depends on the user connection speed , the higher the speed the costy it is
			break;
		case3:(connection_speed == 240);
			totalprice == 2600 + 10;
			break;
		case4:(connection_speed == 480);
			totalprice = 2800 + 10;
			break;
		case5:(connection_speed == 600);
			totalprice = 3000 + 10;
			break;
		case6:(connection_speed == 1000);
			totalprice = 3600 + 10;
			break;
		case7: (connection_speed == 1500);
			totalprice = 4200 + 10;
			break;
		default:
			printf("please enter a valid value \n");
		}
	}
	else if (choose_type == 2) {
		sub_type = "adsl";                          // the other type of connection
		switch (connection_speed) {
		caseA: (connection_speed == 10);
			totalprice = 1600 + 10;
			break;
		caseB: (connection_speed == 15);
			totalprice = 2000 + 10;
			break;
		caseC:(connection_speed == 20);
			totalprice == 2150 + 10;
			break;
		caseD:(connection_speed == 50);
			totalprice = 2350 + 10;
			break;
		caseE:(connection_speed == 100);
			totalprice = 2550 + 10;
			break;
		default:
			printf("please enter a valid value \n");
		}
	}
	else if (choose_type == 3) {  // im not using the official pricing since it will take a lot of time to work on 3 sims type and special offers so ill made my owm
		sub_type = "5g"; // ill do 100da per 1g
		scanf("%f", &gigs);
		while (gigs < 0) {
			printf("please enter a valid number of gigabytes you want to use ");
		}


		totalprice = 100 * gigs;
	}
	// the fixed phone options is a optimal option so ill do it as a boolian

	if (fixopt == 1) { // 600da is obligy + 20 per 1 min
		if (minfixusage >= 0) {
			fixprice = 600 + (20 * minfixusage);
		}
		else {
			printf("please enter a valid minutes ");
		}
	}

	totalprice = totalprice + fixprice;
}














		

 


































}