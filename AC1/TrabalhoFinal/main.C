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

    Funções Extra:
    1. Permitir comentários
    2. Poligono com os veritices indicados. Chamar varias vezes a função de linhas retas.
    3. Copia conteudo de um ficheiro com uma imagem para coordenadas (x,y), este ficheiro é um ja antes criado pelo programa.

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
    while(x >= y){ //blt aqui
        x -= y;
    }
    return x;
}

int sizeImage(int length, int width){
    length = mul(length, width); 
    return length; 
}

char* createImage(int size){
    char *image = malloc(size * sizeof(char)); // Alocar memória para a imagem (Como é char pode ser só o valor direto numa variavel no assembly)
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
        dx = -dx; //Xor aqui
        sx = -1; 
    }
    else if (dx > 0){ // ble
        sx = 1;
    }
    int dy = y2 - y1; 
    if (dy < 0) {  //bgt aqui
        dy = -dy; //Xor aqui
        sy = -1; 
    }
    else if (dy > 0){ //ble 
        sy = 1;
    }

    dy = -dy; //Xor aqui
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

void saveImage(char *image, char *filename, int size, int width){
    FILE *file = fopen(filename, "w");
    int module;
    if (file == NULL) { // bnq zero aqui
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }
    for(int i = 0; i < size; i++){ // bge aqui
        fprintf(file, "%c", image[i]); 
        module = mod(i + 1, width);  // jal aqui
        if (module == 0){ // bnq zero aqui
            fprintf(file, "\n");
        }
    }
    fclose(file);
    return;
}



int main(){
    char filename[100];
    int length, width;
    printf("Digite o nome do ficheiro: \n");
    scanf("%s", filename);
    printf("Digite a largura da imagem: \n");
    scanf("%d", &length);
    printf("Digite a altura da imagem: \n");
    scanf("%d", &width);

    int size = sizeImage(length, width);  // jal aqui
    char *image = createImage(size);  // jal aqui

    saveImage(image, filename, size, width);  // jal aqui
    return 0;
}





// Este trabalho foi integralmente realizado pelos alunos Miguel Viegas e Rodrigo Mata sem recurso a ferramentas de inteligência artificial