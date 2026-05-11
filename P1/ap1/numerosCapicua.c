#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(){
    int num1;

    printf("Qual o número de 3 digitos? \n");
    scanf("%d", &num1);

    if (round(num1/100) == round(num1%10) )
    {
        printf("%d é capícua\n", num1);
    }
    else
    {
        printf("%d não é capícua\n", num1);
    }
    
    return 0;
}