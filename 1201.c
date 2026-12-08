/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 08/12/2026
Objetivo    : Implementar uma Arvore Binaria de Busca com insercao (I),
              remocao (R), pesquisa (P) e impressao nos percursos infixo,
              prefixo e posfixo.
Dificuldade : Entender a remocao: folha e removida direto; no com um filho e
              substituido pelo filho; no com dois filhos recebe o valor do
              antecessor (maior elemento da subarvore esquerda), que entao e
              removido de la.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *cria(int valor) {
    No *no = (No *) malloc(sizeof(No));
    no->valor = valor;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

/* insere (valores repetidos sao ignorados) */
No *insere(No *raiz, int x) {
    if (raiz == NULL)
        return cria(x);

    if (x < raiz->valor)
        raiz->esq = insere(raiz->esq, x);
    else if (x > raiz->valor)
        raiz->dir = insere(raiz->dir, x);

    return raiz;
}

int busca(No *raiz, int x) {
    if (raiz == NULL)
        return 0;
    if (x == raiz->valor)
        return 1;
    if (x < raiz->valor)
        return busca(raiz->esq, x);
    return busca(raiz->dir, x);
}

/* remove x (se nao existir, nao faz nada) e devolve a nova raiz da subarvore */
No *remover(No *raiz, int x) {
    if (raiz == NULL)
        return NULL;

    if (x < raiz->valor) {
        raiz->esq = remover(raiz->esq, x);
    } else if (x > raiz->valor) {
        raiz->dir = remover(raiz->dir, x);
    } else {
        if (raiz->esq == NULL) {          /* sem filho esquerdo */
            No *filho = raiz->dir;
            free(raiz);
            return filho;
        }
        if (raiz->dir == NULL) {          /* sem filho direito */
            No *filho = raiz->esq;
            free(raiz);
            return filho;
        }
        /* dois filhos: antecessor = maior valor da subarvore esquerda */
        No *ant = raiz->esq;
        while (ant->dir != NULL)
            ant = ant->dir;
        raiz->valor = ant->valor;
        raiz->esq = remover(raiz->esq, ant->valor);
    }

    return raiz;
}

/* os tres percursos: 'primeiro' evita espaco depois do ultimo elemento */
void infixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    infixa(raiz->esq, primeiro);
    printf(*primeiro ? "%d" : " %d", raiz->valor);
    *primeiro = 0;
    infixa(raiz->dir, primeiro);
}

void prefixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    printf(*primeiro ? "%d" : " %d", raiz->valor);
    *primeiro = 0;
    prefixa(raiz->esq, primeiro);
    prefixa(raiz->dir, primeiro);
}

void posfixa(No *raiz, int *primeiro) {
    if (raiz == NULL) return;
    posfixa(raiz->esq, primeiro);
    posfixa(raiz->dir, primeiro);
    printf(*primeiro ? "%d" : " %d", raiz->valor);
    *primeiro = 0;
}

void libera(No *raiz) {
    if (raiz == NULL) return;
    libera(raiz->esq);
    libera(raiz->dir);
    free(raiz);
}

int main() {
    No *raiz = NULL;
    char cmd[20];

    while (scanf("%s", cmd) == 1) {
        int x, primeiro = 1;

        if (strcmp(cmd, "I") == 0) {
            scanf("%d", &x);
            raiz = insere(raiz, x);
        } else if (strcmp(cmd, "R") == 0) {
            scanf("%d", &x);
            raiz = remover(raiz, x);
        } else if (strcmp(cmd, "P") == 0) {
            scanf("%d", &x);
            printf("%d %s\n", x, busca(raiz, x) ? "existe" : "nao existe");
        } else if (strcmp(cmd, "INFIXA") == 0) {
            infixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(cmd, "PREFIXA") == 0) {
            prefixa(raiz, &primeiro);
            printf("\n");
        } else if (strcmp(cmd, "POSFIXA") == 0) {
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    libera(raiz);
    return 0;
}
