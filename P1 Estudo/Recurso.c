#include <stdio.h>
#include <stdlib.h>

int somador (int a, int b) {
    return a + b;
}

float media (float notas[], int size) {
    int sum = 0;
    for(int i = 0; i < size; i++) {
        sum += notas[i];
    }
    return (float)sum / size;
} 

int main() {
    /*int num1, num2;
    scanf("%d", &num1);
    scanf("%d", &num2);
    printf("A soma de %d e %d é: %d\n", num1, num2, somador(num1,num2));

    float notas[10];
    for(int i = 0; i < 10;i++){
        scanf("%f", &notas[i]);
    }

    printf("A média das notas é: %.2f\n", media(notas, 10));
    */

    char nome[50];
    fgets(nome, sizeof(nome), stdin);
    printf("O seu nome é: %s\n", nome);

    return 0;
}