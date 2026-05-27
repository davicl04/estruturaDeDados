#include <stdio.h>
#include <stdlib.h>

// Implementando um No de uma árvore binária (cada nó pode ter até 6 FILHOS)

typedef struct No {
    
    int Valor;
    struct No * Filho[6]; // Filho[0], Filho[1], ... , Filho[5];

}No;

No * CriarNo(int Valor);

// Esse é o nó de uma árvore BINÁRIA

int main(){

    No * A = CriarNo(125);
    No * B = CriarNo(216);
    No * C = CriarNo(456);

    A->Filho[0] = B;
    A->Filho[1] = C;

    // Testes de retorno:
    printf("Filho do No: %d\n", A->Filho[0]->Valor);
    printf("Filho do No: %d", A->Filho[1]->Valor);
    
}

No * CriarNo (int Valor){
    No * N = (No *)malloc(sizeof(No));
    
    if (N == NULL) {
        printf("ERRO: não há memória para um novo Nó");
        exit(1);
    }

    N->Valor = Valor;

    for (int i = 0; i <= 5; i++) N->Filho[i] = NULL;
    
    // O grau de N é 0, ou seja, o grau de um Nó é inicialmente 0, pois ainda não possui nenhum filho, N é FOLHA.

    return N;
} 

