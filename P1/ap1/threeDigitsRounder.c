#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    float num1;

    printf("Qual o número a converter?\n");

    scanf("%f", &num1);

    num1 = round(num1*1000) / 1000;

    /*
        num1 = (int) num1; Também converte automatico para int.
    */

    printf("Número arredondado: %.3f\n", num1);

    return 0;
}