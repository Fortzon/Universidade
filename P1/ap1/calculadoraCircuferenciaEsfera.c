#include <stdio.h>
#include <stdlib.h>

int main()
{
    float raio;

    printf("Insira um valor para o raio.\n");
    scanf("%f", &raio);

    printf("O perímetro da circunferência: %f\n", (2 * 3.141593 * raio));
    printf("A área da circunferência: %f\n", (3.141593 * (raio * raio)));
    printf("O volume da esfera: %f\n", (4/3 * 3.141593 * (raio*raio*raio)));

    return 0;
}