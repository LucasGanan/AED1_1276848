/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 08/12/2026
Objetivo    : Construir uma árvore binária de busca com os valores dados e imprimir os percursos prefixo, infixo e posfixo.
Dificuldade : Entender a inserção recursiva na ABB e controlar os espaços para não sobrar espaço depois do último elemento.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int info;
    struct No *esq;
    struct No *dir;
} No;

No *insere(No *r, int valor) {
    if (r == NULL) {
        No *novo = (No *) malloc(sizeof(No));
        if (novo == NULL) exit(1);
        novo->info = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }
    if (valor < r->info)
        r->esq = insere(r->esq, valor);
    else
        r->dir = insere(r->dir, valor);
    return r;
}

/* Cada valor é impresso com um espaço antes: "Pre.: 5 2 7" */
void prefixo(No *r) {
    if (r == NULL) return;
    printf(" %d", r->info);
    prefixo(r->esq);
    prefixo(r->dir);
}

void infixo(No *r) {
    if (r == NULL) return;
    infixo(r->esq);
    printf(" %d", r->info);
    infixo(r->dir);
}

void posfixo(No *r) {
    if (r == NULL) return;
    posfixo(r->esq);
    posfixo(r->dir);
    printf(" %d", r->info);
}

void libera(No *r) {
    if (r == NULL) return;
    libera(r->esq);
    libera(r->dir);
    free(r);
}

int main() {
    int c, n, valor;

    scanf("%d", &c);
    for (int caso = 1; caso <= c; caso++) {
        scanf("%d", &n);
        No *raiz = NULL;
        for (int i = 0; i < n; i++) {
            scanf("%d", &valor);
            raiz = insere(raiz, valor);
        }

        printf("Case %d:\n", caso);
        printf("Pre.:");
        prefixo(raiz);
        printf("\nIn..:");
        infixo(raiz);
        printf("\nPost:");
        posfixo(raiz);
        printf("\n\n");

        libera(raiz);
    }
    return 0;
}
