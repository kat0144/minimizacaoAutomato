\#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ESTADOS 100
#define MAX_SIMBOLOS 100
#define MAX_NOME 50

typedef struct {
    char estados[MAX_ESTADOS][MAX_NOME];
    char alfabeto[MAX_SIMBOLOS][MAX_NOME];
    char transicoes[MAX_ESTADOS][MAX_SIMBOLOS][MAX_NOME];
    char estado_inicial[MAX_NOME];
    char estados_finais[MAX_ESTADOS][MAX_NOME];
    int num_estados;
    int num_simbolos;
    int num_finais;
} AFD;

typedef struct {
    char estados[MAX_ESTADOS][MAX_NOME];
    int tamanho;
} Conjunto;

// Funções auxiliares
int contem(Conjunto *c, char *valor) {
    for (int i = 0; i < c->tamanho; i++) {
        if (strcmp(c->estados[i], valor) == 0)
            return 1;
    }
    return 0;
}

void adicionar(Conjunto *c, char *valor) {
    if (!contem(c, valor)) {
        strcpy(c->estados[c->tamanho], valor);
        c->tamanho++;
    }
}

void copiar_conjunto(Conjunto *dest, Conjunto *orig) {
    dest->tamanho = 0;
    for (int i = 0; i < orig->tamanho; i++)
        adicionar(dest, orig->estados[i]);
}

void mostrar_conjunto(Conjunto *c) {
    printf("{ ");
    for (int i = 0; i < c->tamanho; i++) {
        printf("%s ", c->estados[i]);
    }
    printf("}\n");
}

// Inicialização
void inicializar_afd(AFD *afd) {
    afd->num_estados = 0;
    afd->num_simbolos = 0;
    afd->num_finais = 0;
    for (int i = 0; i < MAX_ESTADOS; i++)
        for (int j = 0; j < MAX_SIMBOLOS; j++)
            strcpy(afd->transicoes[i][j], "∅");
}

// Entrada
void ler_entrada(AFD *afd) {
    printf("=== DADOS DO AFD ===\n");

    // Estados
    printf("Estados (separar por virgula): ");
    char linha[500];
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = 0;

    char *token = strtok(linha, ",");
    while (token != NULL) {
        strcpy(afd->estados[afd->num_estados++], token);
        token = strtok(NULL, ",");
    }

    // Alfabeto
    printf("Simbolos do alfabeto (separar por virgula): ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = 0;

    token = strtok(linha, ",");
    while (token != NULL) {
        strcpy(afd->alfabeto[afd->num_simbolos++], token);
        token = strtok(NULL, ",");
    }

    // Estado inicial
    printf("Estado inicial: ");
    fgets(afd->estado_inicial, sizeof(afd->estado_inicial), stdin);
    afd->estado_inicial[strcspn(afd->estado_inicial, "\n")] = 0;

    // Estados finais
    printf("Estados finais (separar por virgula): ");
    fgets(linha, sizeof(linha), stdin);
    linha[strcspn(linha, "\n")] = 0;

    token = strtok(linha, ",");
    while (token != NULL) {
        strcpy(afd->estados_finais[afd->num_finais++], token);
        token = strtok(NULL, ",");
    }

    // Transições
    printf("\nAgora vamos definir as transicoes\n");
    printf("Para cada estado e cada simbolo, digite o estado destino\n");
    printf("Ex: a,0,b\n");
    printf("Digite 'fim' para terminar:\n");

    while (1) {
        printf("Transicao: ");
        fgets(linha, sizeof(linha), stdin);
        linha[strcspn(linha, "\n")] = 0;

        if (strcmp(linha, "fim") == 0)
            break;

        char e1[MAX_NOME], simb[MAX_NOME], e2[MAX_NOME];
        if (sscanf(linha, "%[^,],%[^,],%s", e1, simb, e2) == 3) {
            int i = -1, j = -1;
            for (int k = 0; k < afd->num_estados; k++)
                if (strcmp(afd->estados[k], e1) == 0)
                    i = k;
            for (int k = 0; k < afd->num_simbolos; k++)
                if (strcmp(afd->alfabeto[k], simb) == 0)
                    j = k;
            if (i != -1 && j != -1)
                strcpy(afd->transicoes[i][j], e2);
            else
                printf("Erro: Estado ou simbolo nao existe!\n");
        }
    }
}

// Mostrar AFD original
void mostrar_afd_original(AFD *afd) {
    printf("\n=== AFD ORIGINAL ===\n");
    printf("Estados: ");
    for (int i = 0; i < afd->num_estados; i++)
        printf("%s ", afd->estados[i]);
    printf("\nAlfabeto: ");
    for (int i = 0; i < afd->num_simbolos; i++)
        printf("%s ", afd->alfabeto[i]);
    printf("\nTransicoes:\n");

    for (int i = 0; i < afd->num_estados; i++) {
        for (int j = 0; j < afd->num_simbolos; j++) {
            printf("  %s --%s--> %s\n", afd->estados[i], afd->alfabeto[j], afd->transicoes[i][j]);
        }
    }

    printf("Estado inicial: %s\n", afd->estado_inicial);
    printf("Estados finais: ");
    for (int i = 0; i < afd->num_finais; i++)
        printf("%s ", afd->estados_finais[i]);
    printf("\n");
}


int main() {
    AFD afd;
    inicializar_afd(&afd);

    printf("MINIMIZADOR DE AFD\n");
    printf("========================================\n");

    ler_entrada(&afd);
    mostrar_afd_original(&afd);

    printf("\n--- (a parte de minimizacao nao implementada aqui) ---\n");
    printf("Este codigo eh a traducao direta da logica de entrada do Python.\n");

    return 0;
}
