#include <stdio.h>
#include <stdlib.h>

// Implementando um No de uma árvore binária

typedef struct No {
    
    int Valor;
    struct No * Esquerda;
    struct No * Direita;

}No;

No * CriarNo(int Valor);
void GerarGraphviz(No *Raiz, FILE *arquivo);

// Esse é o nó de uma árvore BINÁRIA

int main(){

    No * A = CriarNo(10);
    No * B = CriarNo(12);
    No * C = CriarNo(15);
    No * D = CriarNo(16);
    No * E = CriarNo(18);
    No * F = CriarNo(20);

    A->Esquerda = B;
    A->Direita = C;
    B->Esquerda = D;
    B->Direita = E;
    C->Direita = F;

    GerarGraphviz(A, NULL);
    
}

No * CriarNo (int Valor){
    No * N = (No *)malloc(sizeof(No));
    
    if (N == NULL) {
        printf("ERRO: não há memória para um novo Nó");
        exit(1);
    }

    N->Valor = Valor;
    N->Esquerda = NULL;
    N->Direita = NULL;
    
    // O grau de N é 0, ou seja, o grau de um Nó é inicialmente 0, pois ainda não possui nenhum filho, N é FOLHA.

    return N;
} 

void GerarGraphviz(No *Raiz, FILE *arquivo) {

    int raizInicial = 0;

    if (Raiz == NULL) return;

    if (arquivo == NULL) {

        raizInicial = 1;

        arquivo = fopen("arvore.dot", "w");

        if (arquivo == NULL) {
            printf("Erro ao criar arquivo.\n");
            return;
        }

        fprintf(arquivo, "digraph Arvore {\n");
        fprintf(arquivo, "    node [shape=circle];\n\n");
    }

    fprintf(arquivo,
            "    \"%p\" [label=\"%d\"];\n",
            (void *)Raiz,
            Raiz->Valor);

    if (Raiz->Esquerda != NULL) {

        fprintf(arquivo,
                "    \"%p\" -> \"%p\";\n",
                (void *)Raiz,
                (void *)Raiz->Esquerda);

        GerarGraphviz(Raiz->Esquerda, arquivo);
    }

    if (Raiz->Direita != NULL) {

        fprintf(arquivo,
                "    \"%p\" -> \"%p\";\n",
                (void *)Raiz,
                (void *)Raiz->Direita);

        GerarGraphviz(Raiz->Direita, arquivo);
    }

    if (raizInicial) {

        fprintf(arquivo, "}\n");

        fclose(arquivo);
    }
}