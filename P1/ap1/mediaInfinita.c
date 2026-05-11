#include <stdio.h>
#include <stdlib.h>

int main() {
    float num1=1, sum; 
    int count;

    while(num1 != 0)
    {
        printf("Insira um número\n");
        scanf("%f", &num1);
        sum += num1;
        count++;
    }

    printf("Valores introduzidos: %d\n",count-1);
    printf("A média é: %f\n",sum/(count-1));
    
}