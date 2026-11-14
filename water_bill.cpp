#include<stdio.h>
int main() {

	return 0;
}
float waterelec(int water_new_index, int water_old_index, float* tva9)
{
	float ht = 0; // amount befor taxes
	float consumption_amount = 0; // consumption in 3m
	float sanitation_fee = 0; 
	float t_price = 0; // progressive price of water
	int fixed_fee = 100; // 
	int fixed_fee = 100; // 
	if (water_new_index < 0 && water_old_index < 0)
		return -1;
	if (water_new_index < water_old_index)
		return -1;
	consumption_amount = water_new_index - water_old_index;
		if (consumption_amount <= 20) {
			t_price = 6 * consumption_amount;

	}else if(consumption_amount <= 40){
		t_price = (6 * 20) + (consumption_amount - 20) * 20;
	}
	else {
			t_price = (6 * 20) + (20 * 20) + (consumption_amount - 40) * 40;
	}
		if (consumption_amount <= 20) {
			t_price = 6 * consumption_amount;

		}
		else if (consumption_amount <= 40) {
			t_price = (6 * 20) + (consumption_amount - 20) * 20;
		}
		else {
			t_price = (6 * 20) + (20 * 20) + (consumption_amount - 40) * 40;
		}
		sanitation_fee = t_price * 0.1;

		ht = fixed_fee + sanitation_fee + t_price;

		*tva9 += HT * 0.09;

		return ht;
}