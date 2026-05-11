#include <stdlib.h>
#include <stdio.h>


int main(){
    int keys[10];
    int arrayY[10] = {1,2,3,4,5,6,7,8,9,10};
    int arrayZ[10];


    for(int i = 0; i<10; i++)
    {
        scanf("%d", &keys[i]);
    }
    for(int i = 0; i<10; i++)
    {
        printf("%d ",keys[i]);
    }

    for(int i = 10; i>=0; i--)
    {
        printf("%d ",keys[i]);
    }

    for(int i = 0; i<9; i++)
    {
        int j = i+1;
        if(keys[i]==keys[j])
        {
            printf("%d ",keys[i]);
        }
    }

    for(int i = 0; i<10; i++)
    {
        arrayZ[i] = keys[i] - arrayY[i];
    }
    for(int i = 0; i<10; i++)
    {
        printf("%d ",arrayZ[i]);
    }

    return 0;
}