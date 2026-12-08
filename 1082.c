/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 08/12/2026
Objetivo    : Listar os componentes conexos de um grafo nao direcionado
              (ate 26 vertices, rotulados de 'a' a 'z') e contar quantos existem.
Dificuldade : Entender que cada chamada de DFS a partir de um vertice ainda
              nao visitado descobre exatamente um componente conexo.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAX 26

/* DFS: marca todos os vertices alcancaveis a partir de v com o id do componente */
void dfs(int grafo[MAX][MAX], int n, int v, int comp[], int id) {
    comp[v] = id;

    for (int i = 0; i < n; i++) {
        if (grafo[v][i] == 1 && comp[i] == -1) {
            dfs(grafo, n, i, comp, id);
        }
    }
}

int main() {
    int casos;
    scanf("%d", &casos);

    for (int c = 1; c <= casos; c++) {
        int n, m;
        int grafo[MAX][MAX] = {0};
        int comp[MAX];

        scanf("%d %d", &n, &m);

        /* le as arestas (grafo nao direcionado: matriz simetrica) */
        for (int i = 0; i < m; i++) {
            char a, b;
            scanf(" %c %c", &a, &b);
            grafo[a - 'a'][b - 'a'] = 1;
            grafo[b - 'a'][a - 'a'] = 1;
        }

        for (int i = 0; i < n; i++)
            comp[i] = -1;

        printf("Case #%d:\n", c);

        int total = 0;

        /* percorre os vertices em ordem crescente: cada vertice ainda nao
           visitado inicia um novo componente */
        for (int i = 0; i < n; i++) {
            if (comp[i] == -1) {
                dfs(grafo, n, i, comp, total);

                /* imprime os vertices deste componente em ordem crescente */
                for (int j = 0; j < n; j++) {
                    if (comp[j] == total)
                        printf("%c,", 'a' + j);
                }
                printf("\n");

                total++;
            }
        }

        printf("%d connected components\n\n", total);
    }

    return 0;
}
