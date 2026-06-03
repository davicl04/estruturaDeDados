#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    char Valor;
    struct No * Direita;
    struct No * Esquerda;

}No;

No * CriarNo (char V);
void GerarGraphviz(No *Raiz, FILE *arquivo);

int main (){

    No * Raiz = CriarNo('*');
    
    Raiz->Esquerda = CriarNo('/');
    Raiz->Direita = CriarNo('+');
    Raiz->Esquerda->Esquerda = CriarNo('+');
    Raiz->Esquerda->Direita = CriarNo('-');
    Raiz->Esquerda->Esquerda->Esquerda = CriarNo('a');
    Raiz->Esquerda->Esquerda->Direita = CriarNo('b');
    Raiz->Esquerda->Direita->Esquerda = CriarNo('c');
    Raiz->Esquerda->Direita->Direita= CriarNo('d');
    Raiz->Direita->Esquerda = CriarNo('e');
    Raiz->Direita->Direita = CriarNo('f');

    GerarGraphviz(Raiz, NULL);
}

No * CriarNo (char V){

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
            "    \"%p\" [label=\"%c\"];\n",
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