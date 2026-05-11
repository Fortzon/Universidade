#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void copy_file_content()
{
    FILE *file_from, *file_to;
    char filename[100];
    int count;

    printf("Insira o noem do ficheiro a copiar: ");
    scanf("%s", filename);

    file_from = fopen(filename, "r");
    if (file_from == NULL)
    {
        printf("Impossível de abrir o ficheiro %s\n", filename);
        exit(1);
    }

    printf("Insira o nome do ficheiro para onde copiar: ");
    scanf("%s", filename);

    file_to = fopen(filename, "w");
    if (file_to == NULL)
    {
        printf("Impossível de abrir o ficheiro %s\n", filename);
        exit(1);
    }

    while ((count = fgetc(file_from)) != EOF)
    {
        fputc(count, file_to);
    }

    printf("Conteúdo copiado para %s\n", filename);

    fclose(file_from);
    fclose(file_to);
}

int conta_alunos(FILE *file)
{
    int count = 0;
    char ch[500];

    while ( fgets( ch, sizeof ch, file ) != NULL )
    {int maior_nota(int nota[], int sz)
        if ( ch[0] != '\n' && ch[0] != '\0' )
        {
            count++;
        }
    }

    return count;
}

int maior_nota(int nota[], int sz){
    
}

int main()
{
    FILE *file_from, *file_to;
    char filename[100];
    int count;

    printf("Insira o nome do ficheiro a testar: ");
    scanf("%s", filename);

    if ( file_from == NULL )
    {
        fprintf( stderr, "Erro ao abrir o ficheiro!\n" );
        exit( EXIT_FAILURE );
    }

    count = conta_alunos(fopen(filename, "r"));
    printf("Número de alunos: %d\n", count);

    fclose(file_from);

    return 0;
}