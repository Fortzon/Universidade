#include <stdio.h>
#include <stdlib.h>

int main() {
    float eur;
    float usd;

    printf("Qual o valor em euros?\n");

    scanf("%f", &eur );

    usd = round((eur * 0.86)*100) / 100;

    printf("Dólares: %.2f\n", usd);

    return 0;
}