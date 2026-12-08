/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 08/12/2026
Objetivo    : Ordenar os mármores e encontrar a primeira posição de cada número consultado com busca binária.
Dificuldade : Entender como adaptar a busca binária para achar a PRIMEIRA ocorrência quando há números repetidos.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int compara(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}

/* Busca binária que devolve a PRIMEIRA posição de x, ou -1 */
int buscaPrimeiro(int v[], int n, int x) {
    int ini = 0, fim = n - 1, resp = -1;
    while (ini <= fim) {
        int meio = (ini + fim) / 2;
        if (v[meio] == x) {
            resp = meio;
            fim = meio - 1;      /* continua procurando à esquerda */
        } else if (v[meio] < x) {
            ini = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return resp;
}

int main() {
    int n, q, x, caso = 0;
    int *v;

    while (scanf("%d %d", &n, &q) == 2 && (n != 0 || q != 0)) {
        v = (int *) malloc((n > 0 ? n : 1) * sizeof(int));
        if (v == NULL) return 1;
        for (int i = 0; i < n; i++)
            scanf("%d", &v[i]);

        qsort(v, n, sizeof(int), compara);

        printf("CASE# %d:\n", ++caso);
        while (q--) {
            scanf("%d", &x);
            int pos = buscaPrimeiro(v, n, x);
            if (pos == -1)
                printf("%d not found\n", x);
            else
                printf("%d found at %d\n", x, pos + 1);
        }
        free(v);
    }
    return 0;
}
