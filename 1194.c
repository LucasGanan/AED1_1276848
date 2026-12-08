/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 08/12/2026
Objetivo    : Reconstruir uma árvore binária a partir dos percursos prefixo e infixo e imprimir o percurso posfixo.
Dificuldade : Entender que o 1º caractere do prefixo é a raiz e que a posição dela no infixo divide as subárvores esquerda e direita.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    char info;
    struct No *esq;
    struct No *dir;
} No;

No *criaNo(char c) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) exit(1);
    novo->info = c;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* Monta a árvore usando pre[ini..] e in[inIni..inFim].
   *posPre indica qual caractere do prefixo é a próxima raiz. */
No *constroi(char *pre, char *in, int inIni, int inFim, int *posPre) {
    if (inIni > inFim) return NULL;

    char raiz = pre[*posPre];
    (*posPre)++;
    No *no = criaNo(raiz);

    int k = inIni;
    while (in[k] != raiz) k++;   /* posição da raiz no infixo */

    no->esq = constroi(pre, in, inIni, k - 1, posPre);
    no->dir = constroi(pre, in, k + 1, inFim, posPre);
    return no;
}

void posfixo(No *r) {
    if (r == NULL) return;
    posfixo(r->esq);
    posfixo(r->dir);
    printf("%c", r->info);
}

void libera(No *r) {
    if (r == NULL) return;
    libera(r->esq);
    libera(r->dir);
    free(r);
}

int main() {
    int c, n;
    char pre[60], in[60];

    scanf("%d", &c);
    while (c--) {
        scanf("%d %s %s", &n, pre, in);
        int posPre = 0;
        No *raiz = constroi(pre, in, 0, n - 1, &posPre);
        posfixo(raiz);
        printf("\n");
        libera(raiz);
    }
    return 0;
}
