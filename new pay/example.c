#include <stdio.h>
#include "bank.h"

int main() {
    float amount;
    printf("Enter the amount to deposit: ");
    scanf("%f", &amount);

    
    pay(amount);

    return 0;
}