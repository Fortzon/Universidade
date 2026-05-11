#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(){
    int x1, y1, x2, y2;

    printf("Qual o x e y do ponto 1 respetivamente? \n");
    scanf("%d %d", &x1, &y1);
    printf("Qual o x e y do ponto 2 respetivamente? \n");
    scanf("%d %d", &x2, &y2);

    printf("A distância entre os 2 pontos é: %f\n", sqrt(((x2*x1)*(x2*x1)+(y2*y1) * (y2*y1))));
    

    return 0;
}