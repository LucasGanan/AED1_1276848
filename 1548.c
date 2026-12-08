/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 08/12/2026
Objetivo    : Ordenar a fila pela nota (maior primeiro) e contar quantos alunos continuaram na mesma posição.
Dificuldade : Entender que é preciso guardar uma cópia da ordem original antes de ordenar, para comparar posição por posição.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>

/* Insertion Sort em ordem decrescente (maior nota primeiro) */
void ordenaDecrescente(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] < chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

int main() {
    int n, m;
    int original[1005], ordenado[1005];

    scanf("%d", &n);
    while (n--) {
        scanf("%d", &m);
        for (int i = 0; i < m; i++) {
            scanf("%d", &original[i]);
            ordenado[i] = original[i];
        }

        ordenaDecrescente(ordenado, m);

        int naoTrocaram = 0;
        for (int i = 0; i < m; i++)
            if (original[i] == ordenado[i])
                naoTrocaram++;

        printf("%d\n", naoTrocaram);
    }
    return 0;
}
