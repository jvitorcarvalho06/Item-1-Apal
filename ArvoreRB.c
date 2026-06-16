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

ArvRB* raiz;

int cor(struct NO* H) {
    if(H == NULL)
        return BLACK;
    else return H->cor;
}

void trocaCor(struct NO* H) {
    H->cor = !H->cor;
    if(H->esq != NULL)
        H->esq->cor = !H->esq->cor;
    if(H->dir != NULL)
        H->dir->cor = !H->dir->cor;
}

struct NO* RotacionaEsquerda(struct NO* A) {
    struct NO* B = A->dir;
    A->dir = B->esq;
    B->esq = A;
    B->cor = A->cor;
    A->cor = RED;
    return B;
}

struct NO* RotacionaDireita(struct NO* A) {
    struct NO* B = A->esq;
    A->esq = B->dir;
    B->dir = A;
    B->cor = A->cor;
    A->cor = RED;
    return B;
}

int insere_ArvRB(ArvRB* raiz, int valor) {
    int resp;
    *raiz = insereNO(*raiz, valor, &resp);

    if((*raiz) != NULL)
        (*raiz)->cor = BLACK;

    return resp;
}

struct NO* insereNO(struct NO* H, int valor, int *resp) {
    if(H == NULL) {
        struct NO *novo;
        novo = (struct NO*)malloc(sizeof(struct NO));

        if(novo == NULL) {
            *resp = 0;
            return NULL;
        }

        novo->info = valor;
        novo->cor = RED;
        novo->dir = NULL;
        novo->esq = NULL;

        *resp = 1;
        return novo;
    }

    if(valor == H->info)
        *resp = 0; 
    else {
        if(valor < H->info)
            H->esq = insereNO(H->esq, valor, resp);
        else
            H->dir = insereNO(H->dir, valor, resp);
    }

    if(cor(H->dir) == RED && cor(H->esq) == BLACK)
        H = RotacionaEsquerda(H);

    if(cor(H->esq) == RED && cor(H->esq->esq) == RED)
        H = RotacionaDireita(H);

    if(cor(H->esq) == RED && cor(H->dir) == RED)
        trocaCor(H);

    return H;
}

int remove_ArvRB(ArvRB *raiz, int valor) {
    if(consulta_ArvRB(raiz, valor)) {
        struct NO* h = *raiz;
        *raiz = remove_NO(h, valor);

        if(*raiz != NULL)
            (*raiz)->cor = BLACK;

        return 1;
    }
    else
        return 0;
}

struct NO* remove_NO(struct NO* H, int valor) {
    if(valor < H->info) {
        if(cor(H->esq) == BLACK && cor(H->esq->esq) == BLACK)
            H = move2EsqRED(H);

        H->esq = remove_NO(H->esq, valor);
    }
    else {
        if(cor(H->esq) == RED)
            H = RotacionaDireita(H);

        if(valor == H->info && (H->dir == NULL)) {
            free(H);
            return NULL;
        }

        if(cor(H->dir) == BLACK && cor(H->dir->esq) == BLACK)
            H = move2DirRED(H);

        if(valor == H->info) {
            struct NO* x = procuraMenor(H->dir);
            H->info = x->info;
            H->dir = removerMenor(H->dir);
        }
        else
            H->dir = remove_NO(H->dir, valor);
    }

    return balancear(H);
}

struct NO* move2DirRED(struct NO* H) {
    trocaCor(H);

    if(cor(H->esq->esq) == RED) {
        H = RotacionaDireita(H);
        trocaCor(H);
    }

    return H;
}

struct NO* move2EsqRED(struct NO* H) {
    trocaCor(H);
    
    if(cor(H->dir->esq) == RED) {
        H->dir = RotacionaDireita(H->dir);
        H = RotacionaEsquerda(H);
        trocaCor(H);
    }
    return H;
}

struct NO* balancear(struct NO* H) {
    
    if(cor(H->dir) == RED)
        H = RotacionaEsquerda(H);
        
    if(H->esq != NULL && cor(H->esq) == RED && cor(H->esq->esq) == RED)
        H = RotacionaDireita(H);
        
    if(cor(H->esq) == RED && cor(H->dir) == RED)
        trocaCor(H);
        
    return H;
}

struct NO* removerMenor(struct NO* H) {
    if(H->esq == NULL) {
        free(H);
        return NULL;
    }
    if(cor(H->esq) == BLACK && cor(H->esq->esq) == BLACK)
        H = move2EsqRED(H);
        
    H->esq = removerMenor(H->esq);
    return balancear(H);
}

struct NO* procuraMenor(struct NO* atual) {
    struct NO *no1 = atual;
    struct NO *no2 = atual->esq;
    while(no2 != NULL) {
        no1 = no2;
        no2 = no2->esq;
    }
    return no1;
}

struct NO* buscaNO(ArvRB *raiz, int valor) {
    struct NO *atual = *raiz;

    while(atual != NULL) {
        if(valor == atual->info)
            return atual;

        if(valor < atual->info)
            atual = atual->esq;
        else
            atual = atual->dir;
    }

    return NULL;
}

int consulta_ArvRB(ArvRB* raiz, int valor) {
    if (buscaNO(raiz, valor) != NULL)
        return 1;
    return 0;
}