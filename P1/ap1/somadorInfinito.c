#include <stdio.h>
#include <stdlib.h>

int main() {
    float num1=1, sum;

    while(num1 != 0)
    {
        printf("Insira um número\n");
        scanf("%f", &num1);
        sum += num1;
    }

    printf("A soma é: %f\n",sum);
    
}