#include <stdio.h>
#include <stdlib.h>

int main() {
    float num1;
    float num2;
    float aux;

    printf("Insira dois valores porfavor.");

    scanf("%d", &num1, &num2);

    aux = num1;
    num1 = num2;
    num2 = aux;

    printf("Numero 1: %f\n", num2);
    printf("Numero 2: %f\n", num1);

    return 0;
}