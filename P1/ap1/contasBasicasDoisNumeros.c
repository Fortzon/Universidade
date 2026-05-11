#include <stdio.h>
#include <stdlib.h>


int main()
{
int num1, num2;

printf("Insira 2 números porfavor\n");
scanf("%d %d", &num1, &num2);

printf("Esta é a sua soma: %d\n", num1 + num2);
printf("Esta é a sua subtração: %d\n", num1 - num2);
printf("Esta é a sua multiplicação: %d\n", num1 * num2);
printf("Esta é a sua divisão: %d\n", num1 / num2);
printf("Esta é o resto da sua divisão: %d\n", num1 % num2);

return 0;
}