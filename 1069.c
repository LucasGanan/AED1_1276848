/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 08/12/2026
Objetivo    : Verificar quantos diamantes '<>' podem ser extraídos de cada linha, ignorando a areia '.'.
Dificuldade : Entender como a pilha casa cada '>' com o '<' aberto mais recente, como no balanceamento de parênteses.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAX 1010

typedef struct {
    char itens[MAX];
    int topo;
} Pilha;

void inicializa(Pilha *p) { p->topo = 0; }
int vazia(Pilha *p) { return p->topo == 0; }
void empilha(Pilha *p, char c) { p->itens[p->topo++] = c; }
char desempilha(Pilha *p) { return p->itens[--p->topo]; }

int main() {
    int n;
    char linha[MAX];
    if (scanf("%d", &n) != 1) return 0;
    fgets(linha, MAX, stdin);
    while (n--) {
        if (fgets(linha, MAX, stdin) == NULL) linha[0] = '\0';
        Pilha p;
        inicializa(&p);
        int diamantes = 0;
        for (int i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == '<') {
                empilha(&p, '<');
            } else if (linha[i] == '>' && !vazia(&p)) {
                desempilha(&p);
                diamantes++;
            }
        }
        printf("%d\n", diamantes);
    }
    return 0;
}
