#include <stdio.h>
#include <stdlib.h>

int main(){
    int num1, num2;

    printf("Insira dois números. \n");
    scanf("%d %d", &num1, &num2);

    if (num1 % num2)
    {
        printf("%d não é múltiplo de %d.\n", num1, num2);
    }
    else
    {
        printf("%d é múltiplo de %d.\n", num1, num2);
    }
    

    return 0;
}