/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 08/12/2026
Objetivo    : Calcular o minimo de movimentos de caneta para desenhar um
              labirinto (grafo sem ciclos) partindo de um no N e voltando a N,
              sem levantar a caneta do papel.
Dificuldade : Entender que, como nao ha ciclos, cada aresta do labirinto
              alcancavel a partir de N e percorrida duas vezes (ida e volta),
              e que arestas repetidas na entrada (ex.: "4 1" e "1 4") contam
              uma unica vez.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

/* DFS: marca os vertices alcancaveis a partir de v e devolve quantos foram
   visitados (contando v) */
int dfs(int **grafo, int n, int v, int visitado[]) {
    int total = 1;
    visitado[v] = 1;

    for (int i = 0; i < n; i++) {
        if (grafo[v][i] == 1 && !visitado[i]) {
            total += dfs(grafo, n, i, visitado);
        }
    }

    return total;
}

int main() {
    int casos;
    scanf("%d", &casos);

    while (casos--) {
        int origem, n, m;
        scanf("%d", &origem);
        scanf("%d %d", &n, &m);

        /* matriz de adjacencia alocada dinamicamente, preenchida com zero */
        int **grafo = (int **) malloc(n * sizeof(int *));
        for (int i = 0; i < n; i++)
            grafo[i] = (int *) calloc(n, sizeof(int));

        int *visitado = (int *) calloc(n, sizeof(int));

        for (int i = 0; i < m; i++) {
            int a, b;
            scanf("%d %d", &a, &b);
            grafo[a][b] = 1;   /* repetir a mesma aresta nao muda nada */
            grafo[b][a] = 1;
        }

        /* sem ciclos: a componente de 'origem' com k vertices tem k-1 arestas,
           e cada aresta e percorrida duas vezes */
        int vertices = dfs(grafo, n, origem, visitado);
        printf("%d\n", 2 * (vertices - 1));

        for (int i = 0; i < n; i++)
            free(grafo[i]);
        free(grafo);
        free(visitado);
    }

    return 0;
}
