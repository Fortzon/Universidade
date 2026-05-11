#include <stdio.h>
#include <string.h>
int conta_palavras(char s[])
{
    int tamanho = strlen(s), count=0;
    for(int i = 0; i<tamanho; i++)
    {
        if((s[i] != ' ' && s[i] != ',') && (s[i+1] == ' ' || s[i+1] == ','))
        {            
            count++;
        }
        if(i+1 == tamanho && (s[i] != ' ' && s[i] != ','))
        {
            count++;
        }
    }
    return count;
}

int main()
{
    int resultado;
    resultado = conta_palavras("computador, caderno e caneta, alfabeto duzentos pump    ,  asdadasd     ");
    printf("%d\n", resultado);
}