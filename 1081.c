/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 08/12/2026
Objetivo    : Fazer a busca em profundidade (pathR / DFS) em um grafo dirigido e imprimir a hierarquia dos vértices visitados.
Dificuldade : Entender a recursão da DFS, a indentação por profundidade e quando imprimir a linha em branco entre segmentos.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAXV 25

int adj[MAXV][MAXV];   /* matriz de adjacência (grafo dirigido) */
int visitado[MAXV];
int V;

void espacos(int prof) {
    for (int i = 0; i < 2 * prof; i++)
        printf(" ");
}

/* Busca em profundidade (pathR) imprimindo a hierarquia */
void pathR(int v, int prof) {
    visitado[v] = 1;
    for (int w = 0; w < V; w++) {
        if (adj[v][w]) {
            espacos(prof);
            if (!visitado[w]) {
                printf("%d-%d pathR(G,%d)\n", v, w, w);
                pathR(w, prof + 1);
            } else {
                printf("%d-%d\n", v, w);   /* já visitado: só mostra a aresta */
            }
        }
    }
}

int main() {
    int n, e, a, b;

    scanf("%d", &n);
    for (int caso = 1; caso <= n; caso++) {
        scanf("%d %d", &V, &e);
        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < e; i++) {
            scanf("%d %d", &a, &b);
            adj[a][b] = 1;
        }

        printf("Caso %d:\n", caso);
        for (int i = 0; i < V; i++) {
            if (!visitado[i]) {
                int temAresta = 0;
                for (int w = 0; w < V; w++)
                    if (adj[i][w]) temAresta = 1;

                pathR(i, 1);
                if (temAresta)
                    printf("\n");   /* linha em branco após cada segmento */
            }
        }
    }
    return 0;
}
