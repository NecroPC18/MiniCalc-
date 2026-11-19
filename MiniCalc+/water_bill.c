#include<stdio.h>
#include<BillTypes.h>
#include<db_operations.h>
WaterBill bill;
void WaterBillCalc(int water_new_index, int water_old_index, float* tva9,const char *consumer_type)
{
	float ht = 0; // amount befor taxes
	float consumption_amount = 0; // consumption in m3
	float sanitation_fee = 0;
	int fixed_water_fee ; // 
	int fixed_sanitation_fee; // 
	float water_tariff;//
	float sanitation_tariff;//
	float water_cost; // progressive price of water
	float sanitation_cost; // progressive price of sanitation
	int consumertype;//
	float tranche1, tranche2, tranche3, tranche4;//
	float water_tranche1_cost, water_tranche2_cost;//
	float water_tranche3_cost, water_tranche4_cost;//
	float management_fee;
	float water_quality_fee;
	float water_economy_fee;
	float TTC;
	float sanitation_tranche1_cost, sanitation_tranche2_cost;
	float sanitation_tranche3_cost, sanitation_tranche4_cost;
	printf("choose consumer type:\n");
	printf("type 1 for: domestic consumer\n");
	printf("type 2 for: commercial consumer\n");
	printf("type 3 for: Industrial consumer\n");
	scanf("%d", &consumertype);
	//the condition of consumption_amount
	consumption_amount = water_new_index - water_old_index; // check <0 from rami
	if (consumertype == 1) {
		fixed_water_fee = 240;
		fixed_sanitation_fee = 60;
		consumer_type = "domestic consumer";
		if (consumption_amount <= 25)
		{
			tranche1 = consumption_amount;    //we can write less code by give tranch 1 2 3 4 the value 0 in the declaration from rami 
			tranche2 = 0;
			tranche3 = 0;
			tranche4 = 0;
		}
		else if (consumption_amount <= 55)
		{
			tranche1 = 25;
			tranche2 = consumption_amount - 25;
			tranche3 = 0;
			tranche4 = 0;
		}
		else if (consumption_amount <= 82)
		{
			tranche1 = 25;
			tranche2 = 30;
			tranche3 = consumption_amount - 55;
			tranche4 = 0;
		}
		else
		{
			tranche1 = 25;
			tranche2 = 30;
			tranche3 = 27;
			tranche4 = consumption_amount - 82;
		}
		sanitation_tranche1_cost = tranche1 * 2.35;
		sanitation_tranche2_cost = tranche2 * 7.64;
		sanitation_tranche3_cost = tranche3 * 12.93;
		sanitation_tranche4_cost = tranche4 * 15.28;
		water_tranche1_cost = tranche1 * 6.30;
		water_tranche2_cost = tranche2 * 20.48;
		water_tranche3_cost = tranche3 * 34.65;
		water_tranche4_cost = tranche4 * 40.95;			
		water_cost = water_tranche1_cost + water_tranche2_cost
			+ water_tranche3_cost + water_tranche4_cost;
		sanitation_cost = sanitation_tranche1_cost + sanitation_tranche2_cost
			+ sanitation_tranche3_cost + sanitation_tranche4_cost;
		}
	else if (consumertype == 2) {
		consumer_type = "commercial consumer";
		fixed_water_fee = 450;
		fixed_sanitation_fee = 4500;
		//water_cost = consumption_amount * 34.65; //It's not logical to double the cost 34 time!
		//sanitation_cost = consumption_amount * 12.93;
	}
	else if (consumertype == 3) {
		consumer_type = "Industrial consumer";
		fixed_water_fee = 4500;
		fixed_sanitation_fee = 2100;
	//	water_cost = consumption_amount * 40.95; It's not logical to double the cost 40 time! Med Amine
	//	sanitation_cost = consumption_amount * 15.28; Med Amine
	}
	else if (consumertype == 4) {
		consumer_type = "Institutional consumer";
		fixed_water_fee = 4500;
		fixed_sanitation_fee = 2100;
	}
	else {
		printf("Invalid consumer type!\n");
	}
	management_fee = consumption_amount * 3;// Management fee RDG
	water_quality_fee = water_cost * 0.04;	// Water quality fee RQE
	water_economy_fee = water_cost * 0.04;	// Water economy fee REE
	ht = water_cost + sanitation_cost+ fixed_water_fee + fixed_sanitation_fee; //Total before taxes	
	*tva9 += ht * 0.09;
	TTC = ht + *tva9 + management_fee+ water_quality_fee + water_economy_fee;
	// Fill the WaterBill structure with calculated values
	//DON'T FORGET THE COUNTER_ID
	bill.old_water_index = water_old_index;
	bill.new_water_index = water_new_index;
	bill.water_cost = water_cost;
	bill.sanitation_cost = sanitation_cost;
	bill.consumption = consumption_amount;
	bill.fixed_sanitation_fee = fixed_sanitation_fee;
	bill.ht = ht;
	bill.ttc = TTC;
	bill.water_quality_fee = water_quality_fee;
	bill.management_fee = management_fee;	
	bill.fixed_water_fee = fixed_water_fee;
	bill.water_economy_fee = water_economy_fee;
	bill.t1_s = sanitation_tranche1_cost;
	bill.t2_s = sanitation_tranche2_cost;
	bill.t3_s = sanitation_tranche3_cost;
	bill.t4_s = sanitation_tranche4_cost;
	bill.t1_w = water_tranche1_cost;
	bill.t2_w = water_tranche2_cost;
	bill.t3_w = water_tranche3_cost;
	bill.t4_w = water_tranche4_cost;
	SaveWaterDB(bill); //Save the bill to the database
}
