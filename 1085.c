/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1085
Data        : 08/12/2026
Objetivo    : Encontrar o menor comprimento de uma sequência de palavras do idioma de origem ao de destino, sem duas palavras seguidas com a mesma inicial.
Dificuldade : Entender que o estado do Dijkstra precisa guardar o idioma atual E a letra inicial da última palavra usada.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXW 2005              /* máximo de palavras */
#define MAXL (2 * MAXW + 5)    /* máximo de idiomas */
#define TAM_HASH 8192
#define NENHUMA 26             /* "nenhuma letra anterior" (início) */
#define INF 1000000000

/* ---------- Mapa idioma (string) -> número, usando tabela hash ---------- */
char nomeIdioma[MAXL][55];
int tabelaHash[TAM_HASH];
int numIdiomas;

unsigned int funcaoHash(char *s) {
    unsigned int h = 5381;
    while (*s) h = h * 33 + (unsigned char)(*s++);
    return h % TAM_HASH;
}

int idDoIdioma(char *s) {
    unsigned int h = funcaoHash(s);
    while (tabelaHash[h] != -1) {
        if (strcmp(nomeIdioma[tabelaHash[h]], s) == 0)
            return tabelaHash[h];
        h = (h + 1) % TAM_HASH;          /* sondagem linear */
    }
    strcpy(nomeIdioma[numIdiomas], s);
    tabelaHash[h] = numIdiomas;
    return numIdiomas++;
}

/* ---------- Grafo: idiomas são vértices, palavras são arestas ---------- */
int cabeca[MAXL];                 /* início da lista de cada idioma */
int destino[2 * MAXW], palavra[2 * MAXW], proxAresta[2 * MAXW];
int numArestas;
int tamPalavra[MAXW];
int letraInicial[MAXW];

void addAresta(int de, int para, int w) {
    destino[numArestas] = para;
    palavra[numArestas] = w;
    proxAresta[numArestas] = cabeca[de];
    cabeca[de] = numArestas++;
}

/* ---------- Heap mínimo para o Dijkstra ---------- */
typedef struct {
    int dist, idioma, letra;
} Estado;

Estado heap[MAXL * 27 + 10];
int tamHeap;

void sobe(int i) {
    while (i > 0) {
        int pai = (i - 1) / 2;
        if (heap[pai].dist <= heap[i].dist) break;
        Estado t = heap[pai]; heap[pai] = heap[i]; heap[i] = t;
        i = pai;
    }
}

void desce(int i) {
    while (1) {
        int menor = i, e = 2 * i + 1, d = 2 * i + 2;
        if (e < tamHeap && heap[e].dist < heap[menor].dist) menor = e;
        if (d < tamHeap && heap[d].dist < heap[menor].dist) menor = d;
        if (menor == i) break;
        Estado t = heap[menor]; heap[menor] = heap[i]; heap[i] = t;
        i = menor;
    }
}

void push(int dist, int idioma, int letra) {
    heap[tamHeap].dist = dist;
    heap[tamHeap].idioma = idioma;
    heap[tamHeap].letra = letra;
    sobe(tamHeap++);
}

Estado pop() {
    Estado topo = heap[0];
    heap[0] = heap[--tamHeap];
    desce(0);
    return topo;
}

/* dist[idioma][letra inicial da última palavra usada] */
int dist[MAXL][27];

int main() {
    int m;
    char o[55], d[55], i1[55], i2[55], p[55];

    while (scanf("%d", &m) == 1 && m != 0) {
        memset(tabelaHash, -1, sizeof(tabelaHash));
        numIdiomas = 0;
        numArestas = 0;
        for (int k = 0; k < MAXL; k++)
            cabeca[k] = -1;

        scanf("%s %s", o, d);
        int origem = idDoIdioma(o);
        int alvo = idDoIdioma(d);

        for (int i = 0; i < m; i++) {
            scanf("%s %s %s", i1, i2, p);
            int a = idDoIdioma(i1);
            int b = idDoIdioma(i2);
            tamPalavra[i] = strlen(p);
            letraInicial[i] = p[0] - 'a';
            addAresta(a, b, i);               /* a palavra liga os dois idiomas */
            addAresta(b, a, i);
        }

        for (int i = 0; i < numIdiomas; i++)
            for (int l = 0; l < 27; l++)
                dist[i][l] = INF;

        /* Dijkstra sobre estados (idioma atual, letra inicial da última palavra) */
        tamHeap = 0;
        dist[origem][NENHUMA] = 0;
        push(0, origem, NENHUMA);
        int resposta = -1;

        while (tamHeap > 0) {
            Estado atual = pop();
            if (atual.dist > dist[atual.idioma][atual.letra]) continue;
            if (atual.idioma == alvo) {        /* primeira vez que chega = menor */
                resposta = atual.dist;
                break;
            }
            for (int e = cabeca[atual.idioma]; e != -1; e = proxAresta[e]) {
                int w = palavra[e];
                if (letraInicial[w] == atual.letra) continue;   /* mesma inicial: proibido */
                int nd = atual.dist + tamPalavra[w];
                int nIdioma = destino[e];
                int nLetra = letraInicial[w];
                if (nd < dist[nIdioma][nLetra]) {
                    dist[nIdioma][nLetra] = nd;
                    push(nd, nIdioma, nLetra);
                }
            }
        }

        if (resposta == -1)
            printf("impossivel\n");
        else
            printf("%d\n", resposta);
    }
    return 0;
}
