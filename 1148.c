/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 08/12/2026
Objetivo    : Calcular o tempo mínimo para enviar uma carta entre cidades, sabendo que dentro do mesmo país o envio é instantâneo.
Dificuldade : Entender que 'mesmo país' são as componentes fortemente conexas (Kosaraju) e que essas arestas passam a custar 0 no Dijkstra.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAXN 505
#define INF 1000000000

int peso[MAXN][MAXN];      /* 0 = sem acordo; senão, menor tempo X -> Y */
int n;

/* ---------- Kosaraju: descobre os "países" (componentes fortemente conexas) ---------- */
int visitado[MAXN], ordem[MAXN], tamOrdem;
int comp[MAXN];

void dfs1(int v) {                     /* DFS no grafo original */
    visitado[v] = 1;
    for (int w = 1; w <= n; w++)
        if (peso[v][w] && !visitado[w])
            dfs1(w);
    ordem[tamOrdem++] = v;             /* empilha ao terminar */
}

void dfs2(int v, int c) {              /* DFS no grafo invertido */
    comp[v] = c;
    for (int w = 1; w <= n; w++)
        if (peso[w][v] && comp[w] == -1)
            dfs2(w, c);
}

/* ---------- Dijkstra O(N^2) com matriz ---------- */
int dist[MAXN], fechado[MAXN];

int dijkstra(int origem, int destino) {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        fechado[i] = 0;
    }
    dist[origem] = 0;

    for (int it = 0; it < n; it++) {
        int u = -1;
        for (int i = 1; i <= n; i++)
            if (!fechado[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        if (u == -1 || dist[u] == INF) break;
        if (u == destino) break;
        fechado[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (peso[u][v]) {
                /* mesmo país = envio eletrônico instantâneo */
                int custo = (comp[u] == comp[v]) ? 0 : peso[u][v];
                if (dist[u] + custo < dist[v])
                    dist[v] = dist[u] + custo;
            }
        }
    }
    return dist[destino];
}

int main() {
    int e, x, y, h, k, o, d;

    while (scanf("%d %d", &n, &e) == 2 && (n != 0 || e != 0)) {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                peso[i][j] = 0;

        for (int i = 0; i < e; i++) {
            scanf("%d %d %d", &x, &y, &h);
            if (peso[x][y] == 0 || h < peso[x][y])   /* guarda o menor tempo */
                peso[x][y] = h;
        }

        /* Kosaraju */
        memset(visitado, 0, sizeof(visitado));
        tamOrdem = 0;
        for (int i = 1; i <= n; i++)
            if (!visitado[i]) dfs1(i);

        for (int i = 1; i <= n; i++) comp[i] = -1;
        int numComp = 0;
        for (int i = tamOrdem - 1; i >= 0; i--)
            if (comp[ordem[i]] == -1)
                dfs2(ordem[i], numComp++);

        scanf("%d", &k);
        while (k--) {
            scanf("%d %d", &o, &d);
            int r = dijkstra(o, d);
            if (r == INF)
                printf("Nao e possivel entregar a carta\n");
            else
                printf("%d\n", r);
        }
        printf("\n");
    }
    return 0;
}
