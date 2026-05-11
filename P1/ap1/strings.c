#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int tamanho(char string[])
{
    return strlen(string);
}

void letras(char string[])
{
    /*for(int i = 0; i<tamanho(string); i++)
    {
        printf("%c\n", string[i]);
    }
    */

    int j = 0;
    while(j != tamanho(string))
    {
        printf("%c\n", string[j]);
        j++;
    }
}

void letras_inv(char string[])
{
    int j = tamanho(string);
    while(j != -1)
    {
        printf("%c\n", string[j]);
        j--;
    }
} 

void sub_cadeia(char string[])
{
    char stringComposed[tamanho(string)];
    int j = 0;
    while(j != tamanho(string) - 2)
    {
        stringComposed[j] = string[j];
        stringComposed[j+1] = '\0'; 
        puts(stringComposed);
        j++;
    }
}

void espelho(char string[])
{
    char stringComposed[tamanho(string)];
    int j = tamanho(string) - 1;
    int i = 0;
    while(j != -1)
    {
        stringComposed[i] = string[j];
        i++;
        j--;
    }
    stringComposed[i] = '\0';
    puts(strcat(string, stringComposed));

}

void palindromo(char string[])
{
    char string_rev[tamanho(string)];

    int j = tamanho(string) - 1;
    int i = 0;
    while(j != -1)
    {
        string_rev[i] = string[j];
        i++;
        j--;
    }
    string_rev[i] = '\0';

    puts(string);
    puts(string_rev);

    if(strcmp(string,string_rev) == 0)
    {
        printf("Sim\n");
    }
    else{
        printf("Não\n");
    }
}

int main()
{
    char string[20];
    fgets(string, sizeof(string), stdin);

    printf("%d\n",tamanho(string));

    letras(string);

    letras_inv(string);

    sub_cadeia(string);

    espelho(string);

    palindromo(string);
    return 0;
}