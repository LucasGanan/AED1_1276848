/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 08/12/2026
Objetivo    : Reconstruir uma arvore binaria a partir dos percursos prefixo e
              infixo (letras sem repeticao) e imprimir o percurso posfixo.
Dificuldade : Entender que o primeiro caractere do prefixo e a raiz, e que a
              posicao dessa raiz no infixo separa as letras da subarvore
              esquerda das da direita; o mesmo raciocinio vale recursivamente.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    char valor;
    struct No *esq;
    struct No *dir;
} No;

/* Cria a arvore usando:
   - prefixo[*pos] : proxima raiz a ser usada (pos avanca a cada no criado)
   - infixo[ini..fim] : trecho do infixo que corresponde a esta subarvore */
No *constroi(char prefixo[], char infixo[], int *pos, int ini, int fim) {
    if (ini > fim)
        return NULL;

    No *no = (No *) malloc(sizeof(No));
    no->valor = prefixo[(*pos)++];

    /* acha a raiz dentro do infixo */
    int k = ini;
    while (infixo[k] != no->valor)
        k++;

    no->esq = constroi(prefixo, infixo, pos, ini, k - 1);
    no->dir = constroi(prefixo, infixo, pos, k + 1, fim);

    return no;
}

/* posfixo: esquerda, direita, raiz */
void posfixo(No *raiz) {
    if (raiz == NULL)
        return;

    posfixo(raiz->esq);
    posfixo(raiz->dir);
    printf("%c", raiz->valor);
}

void libera(No *raiz) {
    if (raiz == NULL)
        return;

    libera(raiz->esq);
    libera(raiz->dir);
    free(raiz);
}

int main() {
    char prefixo[100], infixo[100];

    while (scanf("%s %s", prefixo, infixo) == 2) {
        int n = strlen(prefixo);
        int pos = 0;

        No *raiz = constroi(prefixo, infixo, &pos, 0, n - 1);

        posfixo(raiz);
        printf("\n");

        libera(raiz);
    }

    return 0;
}
