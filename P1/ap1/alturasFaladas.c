#include <stdio.h>
#include <stdlib.h>

int main(){
    float height;

    printf("Insira a altura. \n");
    scanf("%f", &height);

    if(height < 1.30)
    {
        printf("A pessoa é baíxissima\n");
    }
    else{
        if(height >= 1.30 && height < 1.60)
        {
            printf("A pessoa é baixa\n");
        }
        else{
            if(height>= 1.60 && height < 1.75)
            {
                printf("A pessoa é mediana\n");
            }
            else{
                if(height>= 1.75 && height <= 1.90)
                {
                    printf("A pessoa é alta\n");
                }
                else {
                    printf("A pessoa é altíssima\n");
                }
            }
        }
    }
    

    return 0;
}