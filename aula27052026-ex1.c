#include <stdio.h>
#include <stdlib.h>

// Implementando um No de uma árvore binária

typedef struct No {
    
    int Valor;
    struct No * Filho_A;
    struct No * Filho_B;

}No;

No * CriarNo(int Valor);

// Esse é o nó de uma árvore BINÁRIA

int main(){

    No * A = CriarNo(125);
    No * B = CriarNo(216);
    No * C = CriarNo(456);

    A->Filho_A = B;
    A->Filho_B = A;

    printf("Filho do Nó: %d", A->Filho_A);
    printf("Filho do Nó: %d", A->Filho_B);

    
}

No * CriarNo (int Valor){
    No * N = (No *)malloc(sizeof(No));
    
    if (N == NULL) {
        printf("ERRO: não há memória para um novo Nó");
        exit(1);
    }

    N->Valor = Valor;
    N->Filho_A = NULL;
    N->Filho_B = NULL; 
    
    // O grau de N é 0, ou seja, o grau de um Nó é inicialmente 0, pois ainda não possui nenhum filho, N é FOLHA.

    return N;
} 