#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int NUM_FILIAIS = 4;

typedef struct produto {
    char nome[50];
    float preco;
    int estoque[4];
    struct produto *proximo;
} Produto;

Produto *inicio = NULL;

void inserirProduto() {
    Produto *novo = (Produto*)malloc(sizeof(Produto));
    
    if (novo == NULL) {
        printf("\nERRO: Memoria insuficiente!\n");
        return;
    }
    
    printf("\n--- Cadastro de Produto ---\n");
    printf("Nome do produto: ");
    scanf(" %[^\n]", novo->nome);
    
    printf("Preco do produto: R$ ");
    scanf("%f", &novo->preco);
    
    printf("Estoque por filial:\n");
    for (int i = 0; i < NUM_FILIAIS; i++) {
        printf("Filial %d: ", i + 1);
        scanf("%d", &novo->estoque[i]);
    }
    
    novo->proximo = inicio;
    inicio = novo;
    
    printf("\nProduto cadastrado com sucesso!\n");
}

void listarProdutos() {
    if (inicio == NULL) {
        printf("\nNenhum produto cadastrado.\n");
        return;
    }
    
    printf("\n--- Lista de Produtos ---\n");
    Produto *atual = inicio;
    int contador = 1;
    
    while (atual != NULL) {
        printf("\nProduto %d:\n", contador);
        printf("Nome: %s\n", atual->nome);
        printf("Preco: R$ %.2f\n", atual->preco);
        printf("Estoque por filial:\n");
        
        int totalEstoque = 0;
        for (int i = 0; i < NUM_FILIAIS; i++) {
            printf("  Filial %d: %d unidades\n", i + 1, atual->estoque[i]);
            totalEstoque += atual->estoque[i];
        }
        printf("Estoque total da empresa: %d unidades\n", totalEstoque);
        printf("------------------------\n");
        
        atual = atual->proximo;
        contador++;
    }
}

void liberarMemoria() {
    Produto *atual = inicio;
    while (atual != NULL) {
        Produto *temp = atual;
        atual = atual->proximo;
        free(temp);
    }
    inicio = NULL;
}

int main() {
    int opcao;
    
    do {
        printf("\n=== SISTEMA DE CADASTRO DE PRODUTOS ===\n");
        printf("1 - Inserir produto\n");
        printf("2 - Listar produtos\n");
        printf("3 - Fechar programa\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                inserirProduto();
                break;
            case 2:
                listarProdutos();
                break;
            case 3:
                printf("\nEncerrando o programa...\n");
                liberarMemoria();
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while(opcao != 3);
    
    return 0;
}