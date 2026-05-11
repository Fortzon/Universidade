#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(){
    int num1;

    printf("Qual o número? \n");
    scanf("%d", &num1);

    if (num1 >= 0)
    {
        double raiz = sqrt(num1);
        printf("A raiz quadrada é: %f\n", raiz);
    }
    else
    {
        printf("o número é negativo logo não tem raiz");
    }
    

    return 0;
}