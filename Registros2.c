#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 40

typedef struct {
    int codigo;
    char descricao[100];
    float valor_unitario;
    int qtd_estoque;
} Produto;

int encontrarIndice(Produto p[], int n, int codigo) {
    for (int i = 0; i < n; i++) {
        if (p[i].codigo == codigo) return i;
    }
    return -1;
}

void cadastrarProduto(Produto p[], int *n) {
    if (*n >= MAX_PRODUTOS) {
        printf("Erro: Estoque da papelaria lotado!\n");
        return;
    }
    printf("Codigo: ");
    scanf("%d", &p[*n].codigo);
    printf("Descricao: ");
    scanf(" %[^\n]s", p[*n].descricao);
    printf("Valor Unitario: ");
    scanf("%f", &p[*n].valor_unitario);
    printf("Quantidade em estoque: ");
    scanf("%d", &p[*n].qtd_estoque);
    (*n)++;
    printf("Produto cadastrado com sucesso!\n");
}

void alterarPreco(Produto p[], int n, int codigo) {
    int i = encontrarIndice(p, n, codigo);
    if (i != -1) {
        printf("Novo valor para %s: ", p[i].descricao);
        scanf("%f", &p[i].valor_unitario);
    } else printf("Produto nao encontrado.\n");
}

float obterPreco(Produto p[], int n, int codigo) {
    int i = encontrarIndice(p, n, codigo);
    return (i != -1) ? p[i].valor_unitario : -1.0;
}

int obterEstoque(Produto p[], int n, int codigo) {
    int i = encontrarIndice(p, n, codigo);
    return (i != -1) ? p[i].qtd_estoque : -1;
}

void realizarVenda(Produto p[], int n, int codigo, int qtdDesejada) {
    int i = encontrarIndice(p, n, codigo);
    if (i == -1) {
        printf("Produto inexistente.\n");
        return;
    }

    if (p[i].qtd_estoque == 0) {
        printf("AVISO: Produto %s com estoque ZERO.\n", p[i].descricao);
    } 
    else if (qtdDesejada <= p[i].qtd_estoque) {
        p[i].qtd_estoque -= qtdDesejada;
        printf("Venda realizada! Valor a pagar: R$ %.2f\n", qtdDesejada * p[i].valor_unitario);
    } 
    else {
        char op;
        printf("Estoque insuficiente (%d disponiveis). Deseja levar todo o estoque atual? (s/n): ", p[i].qtd_estoque);
        scanf(" %c", &op);
        if (op == 's' || op == 'S') {
            float total = p[i].qtd_estoque * p[i].valor_unitario;
            p[i].qtd_estoque = 0;
            printf("Venda parcial realizada! Valor a pagar: R$ %.2f\n", total);
        }
    }
}

void atualizarEstoque(Produto p[], int n, int codigo) {
    int i = encontrarIndice(p, n, codigo);
    if (i != -1) {
        printf("Nova quantidade em estoque para %s: ", p[i].descricao);
        scanf("%d", &p[i].qtd_estoque);
    } else printf("Produto nao encontrado.\n");
}

void exibirTodos(Produto p[], int n) {
    printf("\n--- Lista de Produtos ---\n");
    for (int i = 0; i < n; i++) {
        printf("Cod: %d | Desc: %s | Preco: R$%.2f\n", p[i].codigo, p[i].descricao, p[i].valor_unitario);
    }
}

void exibirEstoqueZero(Produto p[], int n) {
    printf("\n--- Produtos com estoque esgotado ---\n");
    for (int i = 0; i < n; i++) {
        if (p[i].qtd_estoque == 0) {
            printf("Cod: %d | Desc: %s\n", p[i].codigo, p[i].descricao);
        }
    }
}

int main(void) {
    Produto estoque[MAX_PRODUTOS];
    int totalCadastrados = 0;
    return 0;
}