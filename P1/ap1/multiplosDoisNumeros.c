#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1, num2;

    printf("Insira dois números\n");
    scanf("%d %d", &num1, &num2);

    for(int i=1; i<=50;i++)
    {
        if(i%num1==0 || i%num2 ==0){
            printf("%d\n",i);
        }
    }
}