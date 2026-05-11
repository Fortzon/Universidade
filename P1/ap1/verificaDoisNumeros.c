#include <stdio.h>
#include <stdlib.h>

int main() {
    int num1, num2;

    printf("Insira dois números\n");
    scanf("%d %d", &num1, &num2);

    if(num1 > num2){
        printf("1\n");
    }
    else{
        if(num1 == num2){
            printf("0\n");
        }
        else{
            printf("-1\n");
        }
    }
}