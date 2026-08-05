#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 8
#define NAVIOS 3

typedef struct {
    char nome[50];
    int tentativas;
} Jogador;

void inicializarTabuleiro(char tabuleiro[TAM][TAM]);
void mostrarTabuleiro(char tabuleiro[TAM][TAM]);
void posicionarNavios(char tabuleiro[TAM][TAM]);
void realizarAtaque(char tabuleiro[TAM][TAM], int *naviosDestruidos, Jogador *jogador);
void salvarResultado(Jogador jogador);
void lerResultado();

int main() {
    char tabuleiro[TAM][TAM];
    Jogador jogador;
    int naviosDestruidos = 0;

    printf("===== BATALHA NAVAL =====\n");
    printf("Nome do jogador: ");
    fgets(jogador.nome, sizeof(jogador.nome), stdin);
    jogador.nome[strcspn(jogador.nome, "\n")] = '\0';
    jogador.tentativas = 0;

    inicializarTabuleiro(tabuleiro);
    posicionarNavios(tabuleiro);

    while (naviosDestruidos < NAVIOS) {
        mostrarTabuleiro(tabuleiro);
        realizarAtaque(tabuleiro, &naviosDestruidos, &jogador);
    }

    printf("\nPARABENS!\n");
    printf("TODOS OS NAVIOS FORAM DESTRUIDOS!\n");

    printf("\nQuantidade de tentativas realizadas: %d\n", jogador.tentativas);

    salvarResultado(jogador);
    printf("\n===== HISTORICO =====\n");
    lerResultado();

    return 0;
}

void inicializarTabuleiro(char tabuleiro[TAM][TAM]) {
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            tabuleiro[i][j] = '~';
        }
    }
}

void posicionarNavios(char tabuleiro[TAM][TAM]) {
    tabuleiro[1][2] = 'N';
    tabuleiro[3][5] = 'N';
    tabuleiro[6][1] = 'N';
}

void mostrarTabuleiro(char tabuleiro[TAM][TAM]) {
    printf("\n   ");
    for (int j = 0; j < TAM; j++) {
        printf("%d ", j);
    }
    printf("\n");

    for (int i = 0; i < TAM; i++) {
        printf("%d  ", i);
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j] == 'N') {
                printf("~ ");
            } else {
                printf("%c ", tabuleiro[i][j]);
            }
        }
        printf("\n");
    }
}

void realizarAtaque(char tabuleiro[TAM][TAM], int *naviosDestruidos, Jogador *jogador) {
    int linha, coluna;

    printf("\nLinha: ");
    scanf("%d", &linha);
    printf("Coluna: ");
    scanf("%d", &coluna);

    if (linha < 0 || linha >= TAM) {
        printf("Posicao invalida\n");
        return;
    }
    if (coluna < 0 || coluna >= TAM) {
        printf("Posicao invalida\n");
        return;
    }

    if (tabuleiro[linha][coluna] == 'X' || tabuleiro[linha][coluna] == 'O') {
        printf("Posicao ja utilizada\n");
        return;
    }

    if (tabuleiro[linha][coluna] == 'N') {
        printf("ACERTOU!\n");
        tabuleiro[linha][coluna] = 'X';
        (*naviosDestruidos)++;
        jogador->tentativas++;
    } else {
        printf("AGUA!\n");
        tabuleiro[linha][coluna] = 'O';
        jogador->tentativas++;
    }
}

void salvarResultado(Jogador jogador) {
    FILE *arquivo = fopen("historico.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    fprintf(arquivo, "%s %d\n", jogador.nome, jogador.tentativas);
    fclose(arquivo);
}

void lerResultado() {
    FILE *arquivo = fopen("historico.txt", "r");
    if (arquivo == NULL) {
        printf("Nenhum historico encontrado.\n");
        return;
    }

    char nome[50];
    int tentativas;

    while (fscanf(arquivo, "%s %d", nome, &tentativas) == 2) {
        printf("Jogador: %s\n", nome);
        printf("Tentativas: %d\n\n", tentativas);
    }

    fclose(arquivo);
}