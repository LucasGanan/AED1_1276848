/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 08/12/2026
Objetivo    : Calcular o menor custo de pedagio para o veiculo sair da cidade K
              (onde foi consertado) e chegar ao destino C-1 da rota de servico,
              obedecendo a rota assim que passar por uma de suas cidades.
Dificuldade : Entender que a regra "ao entrar na rota, deve segui-la" transforma
              o grafo em um grafo dirigido: a partir de uma cidade da rota so se
              pode ir para a proxima cidade da rota; a partir de uma cidade fora
              da rota pode-se ir para qualquer vizinha. Depois e so aplicar
              Dijkstra.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAX 250
#define INF 1000000000

int main() {
    int n, m, c, k;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) == 4) {
        if (n == 0 && m == 0 && c == 0 && k == 0)
            break;

        int custo[MAX][MAX];
        int dist[MAX], fechado[MAX];

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                custo[i][j] = INF;

        for (int i = 0; i < m; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            /* so cria o arco u -> v se o veiculo puder fazer esse movimento:
               - u fora da rota (u >= c): pode ir para qualquer vizinha;
               - u na rota (u < c): so pode ir para u+1, que tambem esta na rota */
            if (u >= c || (v == u + 1 && v < c))
                custo[u][v] = p;
            if (v >= c || (u == v + 1 && u < c))
                custo[v][u] = p;
        }

        /* Dijkstra a partir de k (O(n^2), com matriz) */
        for (int i = 0; i < n; i++) {
            dist[i] = INF;
            fechado[i] = 0;
        }
        dist[k] = 0;

        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!fechado[i] && (u == -1 || dist[i] < dist[u]))
                    u = i;
            }
            if (u == -1 || dist[u] == INF)
                break;

            fechado[u] = 1;

            for (int v = 0; v < n; v++) {
                if (custo[u][v] != INF && dist[u] + custo[u][v] < dist[v])
                    dist[v] = dist[u] + custo[u][v];
            }
        }

        printf("%d\n", dist[c - 1]);
    }

    return 0;
}
