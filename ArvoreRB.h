#ifndef ArvoreRB_H
#define ArvoreRB_H

typedef struct NO* ArvRB;

int cor(struct NO* H);
void trocaCor(struct NO* H);
struct NO* RotacionaEsquerda(struct NO* A);
struct NO* RotacionaDireita(struct NO* A);
int insere_ArvRB(ArvRB* raiz, int valor);
struct NO* insereNO(struct NO* H, int valor, int *resp);
int remove_ArvRB(ArvRB *raiz, int valor);
struct NO* remove_NO(struct NO* H, int valor);
struct NO* move2DirRED(struct NO* H);
struct NO* move2EsqRED(struct NO* H);
struct NO* balancear(struct NO* H) ;
struct NO* removerMenor(struct NO* H);
struct NO* procuraMenor(struct NO* atual);
struct NO* buscaNO(ArvRB *raiz, int valor);
int consulta_ArvRB(ArvRB* raiz, int valor);

#endif