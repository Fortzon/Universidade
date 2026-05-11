#include <stdio.h>

int main()
{
    float real;
    char digit;
    int number;

    printf("Insira um numero real, um digito e um número respetivamente, porfavor\n");
    scanf("%f %c %d", &real, &digit, &number);

    printf("%d %c %f\n", number, digit, real);

    return 0;
}