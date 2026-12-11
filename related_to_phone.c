int factory(int x , char[] type_sub, int tim_loc,int tim_glo){
    float price;
    if (strcmp(type_sub, "idoom 250") == 0){
        price = 10;
    }
    else if (strcmp(type_sub, "idoom 500") == 0){
        price = 20;
    }
    else if (strcmp(type_sub, "idoom 750") == 0){
        price = 30;
    }
    else{
        printf("Invalid subscription type\n");
        return -1;
    }


}














int func (float hour , float minute, float second){
    int total_sec = hour * 3600 + minute * 60 + second;





    return total_sec;
}