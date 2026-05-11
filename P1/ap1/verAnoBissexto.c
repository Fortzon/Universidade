#include <stdio.h>
#include <stdlib.h>

int main(){
    int year;

    printf("Qual o ano? \n");
    scanf("%d", &year);

    if(year % 4)
    {
        printf("O ano não é bissexto");
    }
    else{
        if(year % 100 == 0 && year % 400 == 0)
        {
            printf("O ano é bissexto\n");
        }
        else{
            if(year % 100)
            {
                printf("O ano é bissexto\n");
            }
            else{
                printf("O ano não é bissexto\n");
            }
        }
    } 

    return 0;
}