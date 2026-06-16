#include <stdio.h>
#include <stdlib.h>
#include "ArvoreRB.h"

#define RED 1
#define BLACK 0

struct NO {
    int info;
    struct NO *esq;
    struct NO *dir;
    int cor;
};

int main() {

    ArvRB* minhaRaiz = (ArvRB*) malloc(sizeof(ArvRB));
    if (minhaRaiz == NULL) return 1;
    *minhaRaiz = NULL; 

    printf("--- TESTANDO INSERCAO ---\n");
    
    insere_ArvRB(minhaRaiz, 40);
    insere_ArvRB(minhaRaiz, 20);
    insere_ArvRB(minhaRaiz, 60);
    insere_ArvRB(minhaRaiz, 10);

    
    if (*minhaRaiz != NULL) {
        printf("Raiz atual: %d\n", (*minhaRaiz)->info);
        if ((*minhaRaiz)->esq != NULL) printf("Filho Esq: %d\n", (*minhaRaiz)->esq->info);
        if ((*minhaRaiz)->dir != NULL) printf("Filho Dir: %d\n", (*minhaRaiz)->dir->info);
    }

    printf("\n--- TESTANDO REMOCAO DO MENOR ---\n");
    
    *minhaRaiz = removerMenor(*minhaRaiz);

    if (*minhaRaiz != NULL) {
        printf("Nova Raiz: %d\n", (*minhaRaiz)->info);
        if ((*minhaRaiz)->esq != NULL) 
            printf("Novo Filho Esq: %d\n", (*minhaRaiz)->esq->info);
        else 
            printf("Filho da esquerda agora eh NULL (menor foi removido).\n");
    }

    free(minhaRaiz);
    return 0;
}