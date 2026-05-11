#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    float usd;
    float eur;

    printf("Qual o valor em dólares?\n");

    scanf("%f\n", &usd );

    eur = round((usd * 0.86)*100) / 100;

    printf("Euros: %.2f\n", eur, "\n");

    return 0;
}