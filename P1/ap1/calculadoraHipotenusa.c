#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int cateto1, cateto2;

    printf("Insira o primeiro cateto\n");
    scanf("%d", &cateto1);
    printf("Insira o segundo cateto\n");
    scanf("%d", &cateto2);

    printf("%d\n", sqrt((cateto1*cateto1 + cateto2*cateto2)));
    
}