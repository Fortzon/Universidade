#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ================= PROTÓTIPOS ================= */

int chamar_menu();

/* Ações tabuleiro */
void criar_tabuleiro();
void destruir_tabuleiro();
void limpar_tabuleiro();
void mostrar_tabuleiro();

/* Turnos e Jogo */
void jogo(int contra_ai, int turno_inicial);
int turno_jogador(int jogador, int contra_ai);
void turno_ai(int jogador);

/* Passos do Jogo */
int verificar_vencedor(int jogador);
int jogar_coluna(int coluna, int jogador);

/* Passos da IA */
int coluna_valida(int coluna);
int proxima_linha_livre(int coluna);
int jogada_vencedora(int coluna, int jogador);
int escolher_melhor_coluna(int jogador);
int movimento_deixa_vitoria_oponente(int coluna, int jogador);

void guardar_jogo(int contra_ai, int turno);
void carregar_jogo();

void remover_ultima_peca(int coluna);

void limpar_buffer();

/* ================= VARIÁVEIS GLOBAIS ================= */


struct tabuleiro{
    int colunas;
    int linhas;
    int **matriz;
    int *historico_jogadas; /* Histórico + Undo */
    int total_jogadas;
    int undos_p1;
    int undos_p2;
};
struct tabuleiro tabuleiro = {7,6,NULL,NULL,0,2,2};

/* ================= UTILITÁRIOS ================= */

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ================= TABULEIRO ================= */

/* Cria tabuleiro, aloca memória e inicializa variáveis */
void criar_tabuleiro() {
    tabuleiro.matriz = malloc(tabuleiro.colunas * sizeof(int *));
    for (int i = 0; i < tabuleiro.colunas; i++){
        tabuleiro.matriz[i] = malloc(tabuleiro.linhas * sizeof(int));
    }
    tabuleiro.historico_jogadas = malloc(tabuleiro.colunas * tabuleiro.linhas * sizeof(int));
    tabuleiro.total_jogadas = 0;
    tabuleiro.undos_p1 = 2;
    tabuleiro.undos_p2 = 2;
}

/* Limpa o tabuleiro definindo tudo como zero */
void limpar_tabuleiro() {
    for (int i = 0; i < tabuleiro.colunas; i++){
        for (int j = 0; j < tabuleiro.linhas; j++){
            tabuleiro.matriz[i][j] = 0;
        }
    }
}

/* Destrói o tabuleiro, apaga a memória */
void destruir_tabuleiro() {
    if (tabuleiro.matriz == NULL) {
        return;
    }

    for (int i = 0; i < tabuleiro.colunas; i++){
        free(tabuleiro.matriz[i]);
    }
    free(tabuleiro.matriz);
    tabuleiro.matriz = NULL;

    free(tabuleiro.historico_jogadas);
    tabuleiro.historico_jogadas = NULL;
}

/* ================= MOSTRAR TABULEIRO ================= */

/* Escreve o tabuleiro em ASCCII */
void mostrar_tabuleiro() {
    system("clear");
    printf("\n");

    for (int i = tabuleiro.linhas - 1; i >= 0; i--) {
        for (int j = 0; j < tabuleiro.colunas; j++) {
            if (tabuleiro.matriz[j][i] == 0)
                printf(". ");
            else if (tabuleiro.matriz[j][i] == 1){
                printf("X ");
            }
            else
            {
                printf("O ");
            }
        }
        printf("\n");
    }

    for (int j = 0; j < tabuleiro.colunas; j++){
        printf("--");
    }
    printf("\n");

    for (int j = 1; j <= tabuleiro.colunas; j++){
        printf("%d ", j);
    }
    printf("\n");
}

/* ================= GUARDAR / CARREGAR ================= */

/* Faz um save do jogo */
void guardar_jogo(int contra_ai, int turno) {
    FILE *f = fopen("savegame.bin", "wb");
    if (f == NULL) {
        printf("Erro ao guardar o jogo! Pressione qualquer tecla para continuar...\n");
        getchar();
        return;
    }

    fwrite(&tabuleiro.colunas, sizeof(int), 1, f);
    fwrite(&tabuleiro.linhas, sizeof(int), 1, f);
    fwrite(&contra_ai, sizeof(int), 1, f);
    fwrite(&turno, sizeof(int), 1, f);

    for (int i = 0; i < tabuleiro.colunas; i++){
        fwrite(tabuleiro.matriz[i], sizeof(int), tabuleiro.linhas, f);
    }

    fwrite(&tabuleiro.total_jogadas, sizeof(int), 1, f);
    fwrite(tabuleiro.historico_jogadas, sizeof(int), tabuleiro.total_jogadas, f);
    fwrite(&tabuleiro.undos_p1, sizeof(int), 1, f);
    fwrite(&tabuleiro.undos_p2, sizeof(int), 1, f);

    fclose(f);
    printf("\nJogo salvo com sucesso! Pressione qualquer tecla para continuar...\n");
    getchar();
}

/* Carrega o save do jogo */
void carregar_jogo() {
    FILE *f = fopen("savegame.bin", "rb");
    if (f == NULL) {
        printf("Nenhum jogo salvo encontrado. Pressione qualquer tecla para continuar...\n");
        getchar();
        return;
    }

    int c, l, ai, t;
    fread(&c, sizeof(int), 1, f);
    fread(&l, sizeof(int), 1, f);
    fread(&ai, sizeof(int), 1, f);
    fread(&t, sizeof(int), 1, f);

    destruir_tabuleiro();
    tabuleiro.colunas = c;
    tabuleiro.linhas = l;
    criar_tabuleiro();

    for (int i = 0; i < tabuleiro.colunas; i++){
        fread(tabuleiro.matriz[i], sizeof(int), tabuleiro.linhas, f);
    }

    fread(&tabuleiro.total_jogadas, sizeof(int), 1, f);
    fread(tabuleiro.historico_jogadas, sizeof(int), tabuleiro.total_jogadas, f);
    fread(&tabuleiro.undos_p1, sizeof(int), 1, f);
    fread(&tabuleiro.undos_p2, sizeof(int), 1, f);

    fclose(f);

    printf("Jogo carregado! Retomando turno do Jogador %d, pressione qualquer tecla para continuar...\n", t);
    getchar();

    jogo(ai, t);
}

/* ================= LÓGICA DO JOGO ================= */

/* Verifica se o tabuleiro está cheio coluna a coluna */
int tabuleiro_cheio() {
    for (int colunas = 0; colunas < tabuleiro.colunas; colunas++) {
        if (tabuleiro.matriz[colunas][tabuleiro.linhas - 1] == 0) {
            return 0;
        }
    }
    return 1;
}

/* Faz a jogada na coluna especificada */
int jogar_coluna(int coluna, int jogador) {
    for (int linha = 0; linha < tabuleiro.linhas; linha++) {
        if (tabuleiro.matriz[coluna][linha] == 0) {
            tabuleiro.matriz[coluna][linha] = jogador;
            tabuleiro.historico_jogadas[tabuleiro.total_jogadas++] = coluna;
            return 1;
        }
    }
    
    printf("Jogada inválida! Coluna cheia. Pressione qualquer tecla para continuar...\n");
    getchar();
    return 0;
}

/* Remove a última peça da coluna especificada */
void remover_ultima_peca(int coluna) {
    for (int i = tabuleiro.linhas - 1; i >= 0; i--) {
        if (tabuleiro.matriz[coluna][i] != 0) {
            tabuleiro.matriz[coluna][i] = 0;
            break;
        }
    }
}

/* Verifica se o jogador especificado venceu */
int verificar_vencedor(int jogador) {
    for (int y = 0; y < tabuleiro.linhas; y++){
        for (int x = 0; x <= tabuleiro.colunas - 4; x++){
            if (tabuleiro.matriz[x][y] == jogador && tabuleiro.matriz[x+1][y] == jogador && tabuleiro.matriz[x+2][y] == jogador && tabuleiro.matriz[x+3][y] == jogador)
            {
                return 1;
            }
        }
    }
    for (int x = 0; x < tabuleiro.colunas; x++){
        for (int y = 0; y <= tabuleiro.linhas - 4; y++){
            if (tabuleiro.matriz[x][y] == jogador && tabuleiro.matriz[x][y+1] == jogador && tabuleiro.matriz[x][y+2] == jogador && tabuleiro.matriz[x][y+3] == jogador){
                return 1;
            }
        }
    }
    for (int x = 0; x <= tabuleiro.colunas - 4; x++){
        for (int y = 3; y < tabuleiro.linhas; y++){
            if (tabuleiro.matriz[x][y] == jogador && tabuleiro.matriz[x+1][y-1] == jogador && tabuleiro.matriz[x+2][y-2] == jogador && tabuleiro.matriz[x+3][y-3] == jogador){
                return 1;
            }
        }
    }

    for (int x = 0; x <= tabuleiro.colunas - 4; x++){
        for (int y = 0; y <= tabuleiro.linhas - 4; y++){
            if (tabuleiro.matriz[x][y] == jogador && tabuleiro.matriz[x+1][y+1] == jogador && tabuleiro.matriz[x+2][y+2] == jogador && tabuleiro.matriz[x+3][y+3] == jogador){
                return 1;
            }
        }
    }

    return 0;
}

/* ================= LOGICA AI ================= */

/* Verifica se a coluna é válida para jogar */
int coluna_valida(int coluna) {
    if (coluna < 0 || coluna >= tabuleiro.colunas) {
        return 0;
    }
    return tabuleiro.matriz[coluna][tabuleiro.linhas - 1] == 0;
}

/* Retorna a próxima linha livre na coluna especificada */
int proxima_linha_livre(int coluna) {
    if (!coluna_valida(coluna)) {
        return -1;
    }
    for (int linha = 0; linha < tabuleiro.linhas; linha++){
        if (tabuleiro.matriz[coluna][linha] == 0){
            return linha;
        }
    }
    return -1;
}

/* Verifica se a jogada na coluna especificada resulta em vitória para o jogador */
int jogada_vencedora(int coluna, int jogador) {
    int linha = proxima_linha_livre(coluna);
    if (linha == -1) {
        return 0; 
    }
    tabuleiro.matriz[coluna][linha] = jogador;
    int vence = verificar_vencedor(jogador);
    tabuleiro.matriz[coluna][linha] = 0;
    return vence;
}

/* Verifica se o movimento na coluna especificada deixa o adversário em posição de vitória */
int movimento_deixa_vitoria_oponente(int coluna, int jogador) {
    int linha = proxima_linha_livre(coluna);
    if (linha == -1) {
        return 1; 
    }
    int adversario = (jogador == 1) ? 2 : 1;
    tabuleiro.matriz[coluna][linha] = jogador;
    int perigoso = 0;
    for (int c = 0; c < tabuleiro.colunas; c++) {
        if (jogada_vencedora(c, adversario)) {
            perigoso = 1; break; 
        }
    }
    tabuleiro.matriz[coluna][linha] = 0;
    return perigoso;
}

/* Escolhe a melhor coluna para jogar para o jogador especificado */
int escolher_melhor_coluna(int jogador) {
    int centro = tabuleiro.colunas / 2;
    int adversario = (jogador == 1) ? 2 : 1;

    for (int c = 0; c < tabuleiro.colunas; c++){
        if (jogada_vencedora(c, jogador)){
            return c;
        }
    }
    for (int c = 0; c < tabuleiro.colunas; c++){
        if (jogada_vencedora(c, adversario)){
            return c;   
        }
    }

    int melhorSeguro = -1;
    int pontuacaoSeguro = -1000000;
    for (int c = 0; c < tabuleiro.colunas; c++) {
        if (!coluna_valida(c)) {
            continue;
        }
        if (movimento_deixa_vitoria_oponente(c, jogador)) {
            continue;
        }
        int d = c - centro;
        int pontuacao = -(d * d);
        if (pontuacao > pontuacaoSeguro) {
            pontuacaoSeguro = pontuacao;
            melhorSeguro = c;
        }
    }
    if (melhorSeguro != -1) {
        return melhorSeguro;
    }

    int melhor = -1;
    int melhorPontuacao = -1000000;
    for (int c = 0; c < tabuleiro.colunas; c++) {
        if (!coluna_valida(c)) {
            continue;
        }
        int d = c - centro;
        int pontuacao = -(d * d);
        if (pontuacao > melhorPontuacao) {
            melhorPontuacao = pontuacao;
            melhor = c;
        }
    }
    return melhor;
}

/* ================= TURNOS ================= */

/* Inicia o turno */
int turno_jogador(int jogador, int contra_ai) {
    char input[20];
    int coluna;
    char *endptr;

    printf("Jogador %d (1-%d | anular | guardar | -1 menu): ", jogador, tabuleiro.colunas);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;

    if (strcmp(input, "guardar") == 0) {
        guardar_jogo(contra_ai, jogador);
        return 0;
    }

    if (strcmp(input, "anular") == 0) {
        int *undos = (jogador == 1) ? &tabuleiro.undos_p1 : &tabuleiro.undos_p2;

        if (*undos > 0 && tabuleiro.total_jogadas >= 2) {
            remover_ultima_peca(tabuleiro.historico_jogadas[--tabuleiro.total_jogadas]);
            remover_ultima_peca(tabuleiro.historico_jogadas[--tabuleiro.total_jogadas]);
            (*undos)--;

            printf("Jogadas anuladas. Undos restantes: %d. Pressione qualquer tecla para continuar...\n", *undos);
        } else {
            printf("Não há jogadas para anular. Pressione qualquer tecla para continuar...\n");
        }
        getchar();
        return 0;
    }

    coluna = strtol(input, &endptr, 10);

    if (coluna == -1) {
        chamar_menu();
        return -1;
    }

    if (*endptr != '\0' || coluna < 1 || coluna > tabuleiro.colunas) {
        printf("Jogada inválida! Coluna inexistente. Digite um número entre 1 e %d. Pressione qualquer tecla para continuar...\n", tabuleiro.colunas);
        getchar();
        return 0;
    }

    coluna--;

    if (!jogar_coluna(coluna, jogador)) {
        return 0;
    }

    return 1;
}

/* ================= IA ================= */

/* Inicia o turno da IA */
void turno_ai(int jogador) {
    if (tabuleiro_cheio()) {
        return;
    }
    int coluna = escolher_melhor_coluna(jogador);
    if (coluna < 0) {
        return;
    }
    jogar_coluna(coluna, jogador);
}

/* ================= LOOP DO JOGO ================= */

void jogo(int contra_ai, int turno_inicial) {
    int turno = turno_inicial;

    while (1) {
        mostrar_tabuleiro();
        int r;

        if (turno == 1 || !contra_ai) {
            r = turno_jogador(turno, contra_ai);
            if (r == -1) {
                return; 
            }
            if (r == 0) {
                continue; 
            }
        } else {
            turno_ai(turno);
        }

        if (verificar_vencedor(turno)) {
            mostrar_tabuleiro();
            printf("Jogador %d venceu! Pressione qualquer tecla para voltar ao menu...\n", turno);
            getchar();
            chamar_menu();
            return;
        }

        if (tabuleiro_cheio()) {
            mostrar_tabuleiro();
            printf("Tabuleiro cheio. O jogo terminou empatado. Pressione qualquer tecla para voltar ao menu...\n");
            getchar();
            chamar_menu();
            return;
        }

        turno = (turno == 1) ? 2 : 1;
    }
}

/* ================= MENU ================= */

int chamar_menu() {
    int op;
    system("clear");

    printf("=== QUATRO EM LINHA ===\n");
    printf("1 - Novo Jogo\n");
    printf("2 - Retomar Jogo\n");
    printf("3 - Configurar Tabuleiro\n");
    printf("0 - Sair\n");
    scanf("%d", &op);
    limpar_buffer();

    switch (op) {
        case 1: {
            system("clear");
            int a;
            printf("1 - Humano vs Humano\n");
            printf("2 - Humano vs Máquina\n");
            printf("3 - Voltar\n");
            scanf("%d", &a);
            limpar_buffer();

            if (a == 3) {
                return chamar_menu();
            }
            limpar_tabuleiro();
            jogo(a == 2, 1);
            return chamar_menu();
        }

        case 2:
            carregar_jogo();
            return chamar_menu();

        case 3:
            destruir_tabuleiro();
            printf("Configurar Tabuleiro\n");
            printf("Tamanho atual do tabuleiro: %d x %d\n", tabuleiro.colunas, tabuleiro.linhas);
            printf("Colunas (>=7): ");
            do
            {
                scanf("%d", &tabuleiro.colunas);
                if(tabuleiro.colunas < 7)
                {
                    printf("Valor inválido! Colunas (>=7): ");
                }
            } while (tabuleiro.colunas < 7);
            system("clear");
            printf("Colunas definidas para %d\n", tabuleiro.colunas);
            printf("Linhas (>=6): ");
            do
            {
                scanf("%d", &tabuleiro.linhas);
                if(tabuleiro.linhas < 6)
                {
                    printf("Valor inválido! Linhas (>=6): ");
                }
            } while (tabuleiro.linhas < 6);
            limpar_buffer();

            criar_tabuleiro();
            limpar_tabuleiro();
            return chamar_menu();  

        case 0:
            destruir_tabuleiro();
            exit(0);

        default:
            printf("Opção do menu inválida!\n");
    }

    return 0;
}

/* ================= MAIN ================= */

int main() {
    srand(time(NULL));
    criar_tabuleiro();
    limpar_tabuleiro();
    chamar_menu();
    return 0;
}

