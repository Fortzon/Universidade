/*
    Geração de imagem: 
    Pixeis brancos - Espaço (ASCII 32); 
    Pixeis pretos: # (ASCII 35)

    Funções obrigatórias:
    1. Pedir nome do ficheiro Check
    2. Interpretar primitivas:
        <largura> <altura> # dimensao da imagem (largura, altura) Check
        p <x> <y> # ponto nas coordenadas (x, y) Check
        r <x1> <y1> <x2> <y2> # retangulo com vertices em (x1, y1) e (x2, y2) Check
        l <x1> <y1> <x2> <y2> # linha reta entre (x1, y1) e (x2, y2) Check
    3. Guardar o resultado das primitvas num array Check
    4. Guardar esse array em um ficheiro ASCII. Check
    5. Main Check

    Funções Extra:
    1. Permitir comentários Check
    2. Poligono com os veritices indicados. Chamar varias vezes a função de linhas retas. Check
    3. Copia conteudo de um ficheiro com uma imagem para coordenadas (x,y), este ficheiro é um ja antes criado pelo programa. Check

    Extras:
    Ignorar virgulas
    Não usar multiplicação, divisão ou resto.

    Notes:
    
    Desenho do tamanho como funciona:

                |
                |
    Width (Y)   |
                |
                |________________
                    Length (X)

    Fazer a linha é só usar o algoritmo do prof (Ta na pagina final do pdf)
    https://stackoverflow.com/questions/46760031/multiplication-as-repeated-addition-based-on-another-function Multiplicação com soma
    https://stackoverflow.com/questions/20222873/using-pointers-as-counters-in-c-language

*/
#include <stdio.h>
#include <stdlib.h>

int mul(int x, int y){
    int res = 0;
    for(int i = 0; i < y; i++){ //ciclo bge aqui
        res += x;
    }
    return res;
}

int mod(int x, int y){
    if (y == 0) return 0;
    while(x >= y){ //blt aqui
        x -= y;
    }
    return x;
}

int charToInt(char *line, int *i)
{
    int res = 0;
    
    while (line[*i] == ' ' || line[*i] == ',') //bne ASSCII 32 e 44
    {
        (*i)++;
    }

    if (line[*i] < '0' || line[*i] > '9') return -1; //bge ASCII 48 ble ASCII 57

    while (line[*i] >= '0' && line[*i] <= '9') // blt ASCII 48 bgt ASCII 57
    {
        res = mul(res, 10) + (line[*i] - '0'); // Esta cena foi feita numa aula copiar o codigo de assembly de la
        (*i)++;
    }

    return res;
}

int sizeImage(int length, int width){
    length = mul(length, width); 
    return length; 
}

char* createImage(int size){
    char *image = malloc(mul(size, sizeof(char))); // Alocar memória para a imagem (Como é char pode ser só o valor direto numa variavel no assembly)
    for(int i = 0; i < size; i++){ // bge aqui
        image[i] = ' '; // ASCCII 32 Inicializar todos os pixels como brancos depois são substituidos com cada pitura preta EZ
    }
    return image;
}

void p(char *image, int x, int y, int length, int width){
    if(x < 0 || x >= length || y < 0 || y >= width) return; // bge, blt, bge, blt aqui
    y = mul(y, length); // jal aqui
    int Pixel = y + x; // Calcular a posição do pixel no array
    image[Pixel] = '#'; // ASCCII 35 
    return;
}

void l(char *image, int x1, int y1, int x2, int y2, int length, int width){
    int sx = 0, sy = 0;
    int dx = x2 - x1; 
    if (dx < 0) {  //bgt aqui
        dx = -dx; 
        sx = -1; 
    }
    else if (dx > 0){ // ble
        sx = 1;
    }
    int dy = y2 - y1; 
    if (dy < 0) {  //bgt aqui
        dy = -dy; 
        sy = -1; 
    }
    else if (dy > 0){ //ble 
        sy = 1;
    }

    dy = -dy; 
    int e = dx + dy;

    while(1){ // jalr loop
        p(image, x1, y1, length, width); // jal aqui
        if (x1 == x2 && y1 == y2) break; //bnq aqui

        int e2;
        e2 = e << 1;

        if (e2 >= dy){ //blt aqui
            e += dy;
            x1 += sx;
        }

        if (e2 <= dx) //bgt aqui
        {
            e += dx;
            y1 += sy;
        }
    }

    return;
}

void r(char *image, int x1, int y1, int x2, int y2, int length, int width){
    l(image, x1, y1, x2, y1, length, width); // SUP
    l(image, x1, y2, x2, y2, length, width); // BAIXO
    l(image, x2, y1, x2, y2, length, width); // DIREITA
    l(image, x1, y1, x1, y2, length, width); // ESQUERDA
    return;
}

void z(char *image, int *xn, int *yn, int vertices, int length, int width)
{
    for (int i=0; i < vertices-1; i++) //bgt aq
    {
        l(image, xn[i], yn[i], xn[i+1], yn[i+1], length, width); // jal aqui
    }
    l(image, xn[vertices-1], yn[vertices-1], xn[0], yn[0], length, width); // jal aqui
    return;
}

void f(char *image, int x, int y, char *filename, int length, int width)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) { // beq zero
        printf("Erro ao abrir o ficheiro\n");
        return;
    }

    int fileX = 0;
    int fileY = 0;
    char c;

    while((c=fgetc(file)) != EOF) // jalr loop quebra com beq
    {
        if(c == '\n') // bne asci 10
        {
            fileY++;
            fileX=0;
        }
        else{
            if(c == '#') // bne asci 35
            {
                p(image, x+fileX, y+fileY, length, width);
            }
            fileX++;
        }
    }

    fclose(file);
}

void saveImage(char *image, char *filename, int size, int length){
    FILE *file = fopen(filename, "w");
    int module;
    if (file == NULL) { // bnq zero aqui
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }
    for(int i = 0; i < size; i++){ // bge aqui
        fprintf(file, "%c", image[i]); 
        module = mod(i + 1, length);  // jal aqui
        if (module == 0){ // bnq zero aqui
            fprintf(file, "\n");
        }
    }
    fclose(file);
    return;
}



int main(){
    char filename[100], line[1000];
    int length=0, width=0, x, y, x2, y2, count;
    printf("Digite o nome do ficheiro: \n");
    scanf("%s", filename);
    FILE *fileMyVG = fopen(filename, "r");
    if(fileMyVG == NULL)
    {
        printf("Erro: Não foi possivel abrir o ficheiro %s\n", filename);
        fclose(fileMyVG);
        return 1;
    }

    if(fgets(line, sizeof(line), fileMyVG))
    {
        int index = 0;
        length = charToInt(line, &index);
        width = charToInt(line, &index);
    }

    if(length <= 0 || width <= 0)
    {
        printf("Dimensões da imagem inválidas.\n");
        fclose(fileMyVG);
        return 1;
    }

    int size = sizeImage(length, width);  // jal aqui
    char *image = createImage(size);  // jal aqui

    if(image == NULL)
    {
        printf("Erro de memória\n");
        free(image);
        fclose(fileMyVG);
        return 1;
    }

    while (fgets(line, sizeof(line), fileMyVG)) {
        x=0, y=0, x2=0, y2=0, count=1;

        switch (line[0])
        {
        case 'p':
            x = charToInt(line, &count);
            y = charToInt(line, &count);
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }
            if (x==-1 || y==-1 || (line[count] != '\0' && line[count] != '\n' && line[count] != '#')) //beq -1
            {
                printf("Erro: Função p inválida\n");
                break; 
            }
            p(image, x, y, length, width);
            break;
        case 'r':
            x = charToInt(line, &count);
            y = charToInt(line, &count);
            x2 = charToInt(line, &count);
            y2 = charToInt(line, &count);
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }
            if (x==-1 || y==-1 || x2==-1 || y2==-1 || (line[count] != '\0' && line[count] != '\n' && line[count] != '#')) //beq -1
            {
                printf("Erro: Função r inválida\n");
                break; 
            }
            r(image, x, y, x2, y2, length, width);
            break;
        
        case 'l':
            x = charToInt(line, &count);
            y = charToInt(line, &count);
            x2 = charToInt(line, &count);
            y2 = charToInt(line, &count);
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }
            if (x==-1 || y==-1 || x2==-1 || y2==-1 || (line[count] != '\0' && line[count] != '\n' && line[count] != '#')) //beq -1
            {
                printf("Erro: Função l inválida\n");
                break; 
            }
            l(image, x, y, x2, y2, length, width);
            break;
        
        case 'z':
            int xn[100], yn[100], vert=0;

            while (vert < 100) // bge
            {
                int valX = charToInt(line, &count);
                int valY = charToInt(line, &count);
                if (valX==-1 || valY==-1) //bne -1
                {
                    if(valX != valY)
                    {
                        printf("Erro de coordenadas incompletas\n");
                        vert--;
                    }
                    break; 
                }
                xn[vert] = valX;
                yn[vert] = valY;
                vert++;
            }
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }
            if (line[count] != '\0' && line[count] != '\n' && line[count] != '#') //beq zero, ASCI 10
            {
                printf("Erro: Função z inválida\n");
                break; 
            }
            if(vert >= 3){
                z(image, xn, yn, vert, length, width);
            }
            break;
        
        case 'f':
            x = charToInt(line, &count);
            y = charToInt(line, &count);
            if (x == -1 || y == -1)
            {
                printf("Erro: Função f inválida\n");
                break;
            }
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }

            char filename2[100];
            int count2=0;
            while (line[count] != '\n' && line[count] != '\0' && line[count]!= ' ' && line[count] != '#')
            {
                filename2[count2] = line[count];
                count2++; count++;
            }
            filename2[count2] = '\0';

            if (filename2[0] == '\0')
            {
                printf("Erro: Nome do ficheiro inválido\n");
                break;
            }
            while (line[count] == ' ' || line[count] == ',') // bne ASCII 32
            {
                count++;
            }
            if (line[count] != '\0' && line[count] != '\n' && line[count] != '#') //beq zero, ASCI 10
            {
                printf("Erro: Função f inválida\n");
                break; 
            }

            f(image, x, y, filename2, length, width);
            break;
        
        case '#':
            break;

        default:
            printf("Comando Inválido\n");
            break;
        }
    }

    saveImage(image, "resultado.txt", size, length);  // jal aqui
    free(image);
    fclose(fileMyVG);
    return 0;
}





// Este trabalho foi integralmente realizado pelos alunos Miguel Viegas e Rodrigo Mata sem recurso a ferramentas de inteligência artificial