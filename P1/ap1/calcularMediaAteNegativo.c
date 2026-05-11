#include <stdio.h>
#include <stdlib.h>

int main() {
    int contador;
    float num, soma, media;
    soma=0;
    contador=0;
    num=0;
    while (num>=0)
    {
        printf("Introduza um numero (<0 para terminar): ");
        scanf( "%f", &num );
        if( num >=0 )
        {
            soma=soma+num;
            contador=contador+1;
        }
    }
    if( contador>0 ){
    media=soma/contador;
    printf("A media dos numeros introduzidos é %f.", media);
    } else
    printf("Não foi introduzido nenhum número");
}
