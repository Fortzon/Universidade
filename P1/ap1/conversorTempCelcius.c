#include <stdio.h>

int main()
{
float tempCelcius;

printf("Insira a temperatura em graus porfavor\n");
scanf("%f", tempCelcius);


printf("A temperatura em Kelvin é: %f\n", tempCelcius + 273.15);
printf("A temperatura em Fahrenheit é: %f\n", tempCelcius * (9/5) + 32);

return 0;
}