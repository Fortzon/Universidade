#include <stdio.h>
#include <stdlib.h>

int main(){
    int x, y;

    printf("Qual o x e y respetivamente? \n");
    scanf("%d %d", &x, &y);

    if (x > 0)
    {
        if(y > 0)
        {
            printf("O ponto encontra-se no quadrante 1\n");
        }
        else{
            if(y < 0)
            {
                printf("O ponto encontra-se no quadrante 4\n");

            }
        }
    }
    else
    {
        if(x < 0)
        {
            if(y > 0)
            {
                printf("O ponto encontra-se no quadrante 2\n");
            }
            else{
                if(y < 0)
                {
                    printf("O ponto encontra-se no quadrante 3\n");
                }
            }
        }
        else{
            if(y == 0)
            {
                printf("O ponto é o ponto de origem\n");
            }
            else
            {
                printf("O ponto não faz parte de um quadrante.\n");
            }
        }
    }
    

    return 0;
}