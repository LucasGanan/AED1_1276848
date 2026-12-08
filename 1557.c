/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 08/12/2026
Objetivo    : Construir matrizes quadradas onde M[i][j] = 2^(i+j), alocadas dinamicamente, e imprimi-las alinhadas à direita.
Dificuldade : Entender a alocação dinâmica de matriz (vetor de ponteiros com malloc/free) e a formatação com largura variável (%*d).
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int **alocaMatriz(int n) {
    int **mat = (int **) malloc(n * sizeof(int *));
    if (mat == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        mat[i] = (int *) malloc(n * sizeof(int));
        if (mat[i] == NULL) {
            for (int j = 0; j < i; j++) free(mat[j]);
            free(mat);
            return NULL;
        }
    }
    return mat;
}

void liberaMatriz(int **mat, int n) {
    for (int i = 0; i < n; i++) free(mat[i]);
    free(mat);
}

int contaDigitos(int x) {
    int d = 1;
    while (x >= 10) { x /= 10; d++; }
    return d;
}

int main() {
    int n;
    while (scanf("%d", &n) == 1 && n != 0) {
        int **mat = alocaMatriz(n);
        if (mat == NULL) return 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                mat[i][j] = 1 << (i + j);
        int t = contaDigitos(mat[n - 1][n - 1]);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) printf(" ");
                printf("%*d", t, mat[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        liberaMatriz(mat, n);
    }
    return 0;
}
