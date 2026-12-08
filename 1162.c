/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 08/12/2026
Objetivo    : Contar quantas trocas entre vagões adjacentes são necessárias para ordenar o trem.
Dificuldade : Entender que o Bubble Sort só troca vizinhos, então o número de trocas dele é exatamente a resposta.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>

/* Bubble Sort que devolve quantas trocas de vizinhos foram feitas */
int bubbleSort(int v[], int n) {
    int trocas = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j] > v[j + 1]) {
                int aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                trocas++;
            }
        }
    }
    return trocas;
}

int main() {
    int n, l;
    int vagoes[55];

    scanf("%d", &n);
    while (n--) {
        scanf("%d", &l);
        for (int i = 0; i < l; i++)
            scanf("%d", &vagoes[i]);
        printf("Optimal train swapping takes %d swaps.\n", bubbleSort(vagoes, l));
    }
    return 0;
}
