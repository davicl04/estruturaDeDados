#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int Valor;
    struct No * Direita;
    struct No * Esquerda;

}No;

No * CriarNo (int V);
No * InserirNo(No * Raiz, int Valor);
void GerarGraphviz(No *Raiz, FILE *arquivo);

int main (){

    No * raiz = CriarNo(50);
    
    InserirNo(raiz, 30);
    InserirNo(raiz, 70);
    InserirNo(raiz, 20);
    InserirNo(raiz, 40);
    InserirNo(raiz, 60);
    InserirNo(raiz, 80);

    InserirNo(raiz, 10);
    InserirNo(raiz, 25);
    InserirNo(raiz, 45);
    InserirNo(raiz, 55);
    InserirNo(raiz, 65);
    InserirNo(raiz, 75);
    InserirNo(raiz, 90);
    InserirNo(raiz, 65);
    InserirNo(raiz, 70);

    GerarGraphviz(raiz, NULL);

}

No * CriarNo (int V){

    No * N = (No *) malloc(sizeof(No));

    if (N == NULL) {
        printf("ERRO: não foi possível armazenar na memória.");
        return NULL;
    }
    

    N->Valor=V;
    N->Esquerda = NULL;
    N->Direita = NULL;

    return N;
}

No * InserirNo(No * Raiz, int Valor){
    if (Raiz == NULL)   return CriarNo(Valor);
    
    if(Raiz->Valor > Valor) Raiz->Esquerda = InserirNo(Raiz->Esquerda, Valor);
    else Raiz->Direita = InserirNo(Raiz->Direita, Valor);

    return Raiz;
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