/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 08/12/2026
Objetivo    : Verificar e substituir os valores nulos e negativos de um vetor por 1, percorrendo-o apenas com ponteiros (sem usar []).
Dificuldade : Entender aritmética de ponteiros: andar com p++ e obter o índice pela diferença p - x.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *x = (int *) malloc(10 * sizeof(int));
    if (x == NULL) return 1;
    int *p;
    for (p = x; p < x + 10; p++) {
        scanf("%d", p);
        if (*p <= 0) *p = 1;
    }
    for (p = x; p < x + 10; p++) {
        printf("X[%d] = %d\n", (int)(p - x), *p);
    }
    free(x);
    return 0;
}
