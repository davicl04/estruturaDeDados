#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 3

typedef struct 
{
    int Chave;

} Item;

typedef struct
{
    Item * Dados;
    int Inicio;
    int Fim;
    int Tamanho;
    int Capacidade;

}Fila;

Fila * CriarFila(int Capacidade);
Item CriarItem (int Chave);
void DestruirFila(Fila * F);
void Enfileirar(Fila * F, Item I);
void ExibirFila(Fila * F);
void EsvaziarFila(Fila * F);

int main (){

    system("cls");

    Fila * Exemplo = CriarFila(10);

    Enfileirar(Exemplo, CriarItem(10));
    Enfileirar(Exemplo, CriarItem(20));
    Enfileirar(Exemplo, CriarItem(30));
    Enfileirar(Exemplo, CriarItem(40));
    Enfileirar(Exemplo, CriarItem(50));

    ExibirFila(Exemplo);

    EsvaziarFila(Exemplo);

    ExibirFila(Exemplo);

    printf("Último atendimento: %d", Exemplo->Dados[Exemplo->Inicio-1]);

    DestruirFila(Exemplo);

    return 0;
}

Item CriarItem (int Chave){

    Item I;
    I.Chave = Chave;
    return I;
}

Fila * CriarFila(int Capacidade){
    Fila * F = (Fila *) malloc(sizeof(Fila));

    if (F == NULL) return NULL;

    F->Capacidade = Capacidade;
    F->Tamanho = 0;
    F->Inicio = -1;
    F->Fim = -1;
    F->Dados = (Item * ) malloc(Capacidade * sizeof(Item));
    
    if (F->Dados == NULL) {
        free(F);
        return NULL;
    }
    return F;
}

void DestruirFila(Fila * F){

    if (F=NULL) return ;
    free(F->Dados);
    free(F);
}

void Enfileirar(Fila * F, Item I){
    if (F->Fim == F-> Capacidade) return;
    if(F->Inicio == -1) F->Inicio = 0;

    F->Fim = (F->Fim + 1);
    F->Dados[F->Fim] = I;
    F->Tamanho++;
}

void ExibirFila(Fila * F){
    printf("Fila:\t");
    for (int i = F->Inicio; i <= F->Fim; i++)
    {
        printf("%d\t", F->Dados[i].Chave);
    }
    printf("\n");
    printf("Tamanho da fila: %d\n", F->Tamanho);
    
}

void EsvaziarFila(Fila * F){
    if(F->Tamanho==0) return;

    F->Inicio = F->Inicio + 1;
    F->Tamanho--;
}