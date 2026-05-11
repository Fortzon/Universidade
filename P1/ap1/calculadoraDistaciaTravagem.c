#include <stdio.h>
#include <stdlib.h>

int main(){
    float velocidade;

    printf("Insira a velocidade em km/h\n");
    scanf("%f", &velocidade);

    printf("A distância de travagem é: %f m\n", 0.5 * ((velocidade/10) * (velocidade/10)));

    return 0;
}