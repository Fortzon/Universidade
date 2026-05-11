#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num1;
    int digitNum1[3];

    printf("Insira um numero inteiro até 3 digitos.\n");
    scanf("%d", &num1);

    for(int i = 0; i < 3; i++)
    {
        int digit = num1 % 10;
        digitNum1[i] = digit;

        num1 /= 10;
    }

    for(int i = 2; i >= 0 ; i--)
    {
        printf("%d\n", digitNum1[i]);
    }

    return 0;
}
