#include <stdio.h>
#include <stdlib.h>

int main() {
    float gasQuant; int gasType, gasDay;

    printf("Insira a quantidade de combustível\n");
    scanf("%f", &gasQuant);

    printf("Insira o tipo. 1:gasoleo, 2:gasolina95, 3:gasolina98\n");
    scanf("%d", &gasType);

    printf("Insira o dia.\n");
    scanf("%d", &gasDay);

    if(gasType == 1){
        if(gasDay > 15 && gasDay > 0)
        {
            printf("O custo é: %f", gasQuant*1.734);
        }
        else
        {
            printf("O custo é: %f", gasQuant*1.711);
        }
    }
    else{
        if(gasType == 2){
            if(gasDay > 15 && gasDay > 0)
            {
                printf("O custo é: %f", gasQuant*1.819);
            }
            else
            {
                printf("O custo é: %f", gasQuant*1.798);
            }
        }
        else{
            if(gasType == 3)
            {
                printf("O custo é: %f", gasQuant*1.838);
            }
            else{
                printf("Reinicie o programa, inseriu um valor inválido\n");
            }
        }
    }
}