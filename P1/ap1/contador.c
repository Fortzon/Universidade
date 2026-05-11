#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1;

    printf("Insira um número\n");
    scanf("%d", &num1);

    for(int i=0; i!=num1; i++)
    {
        printf("%d\n",i);
    }
    for(int i = num1; i!=-1; i--)
    {
        printf("%d\n",i);
    }
    
}