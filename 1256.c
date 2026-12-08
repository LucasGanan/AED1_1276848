/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Lucas Gabriel Ganan de Souza
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 08/12/2026
Objetivo    : Inserir chaves em uma tabela hash com h(x) = x mod M, tratando colisões por encadeamento exterior (listas ligadas), e imprimir a tabela.
Dificuldade : Entender que cada posição da tabela é uma lista ligada e que a nova chave entra no FIM da lista, para manter a ordem de chegada.
Uso de IA   : Sim, usei para corrigir minha lógica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int chave;
    struct No *prox;
} No;

/* Insere a chave no fim da lista da posição h(x) = x mod m */
void insere(No *tabela[], int m, int chave) {
    int pos = chave % m;
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) exit(1);
    novo->chave = chave;
    novo->prox = NULL;

    if (tabela[pos] == NULL) {
        tabela[pos] = novo;
    } else {
        No *aux = tabela[pos];
        while (aux->prox != NULL)
            aux = aux->prox;
        aux->prox = novo;
    }
}

void imprime(No *tabela[], int m) {
    for (int i = 0; i < m; i++) {
        printf("%d -> ", i);
        for (No *aux = tabela[i]; aux != NULL; aux = aux->prox)
            printf("%d -> ", aux->chave);
        printf("\\\n");
    }
}

void libera(No *tabela[], int m) {
    for (int i = 0; i < m; i++) {
        No *aux = tabela[i];
        while (aux != NULL) {
            No *tmp = aux;
            aux = aux->prox;
            free(tmp);
        }
        tabela[i] = NULL;
    }
}

int main() {
    int n, m, c, chave;
    No *tabela[105];

    scanf("%d", &n);
    for (int caso = 0; caso < n; caso++) {
        scanf("%d %d", &m, &c);
        for (int i = 0; i < m; i++)
            tabela[i] = NULL;

        for (int i = 0; i < c; i++) {
            scanf("%d", &chave);
            insere(tabela, m, chave);
        }

        if (caso > 0) printf("\n");   /* linha em branco ENTRE os casos */
        imprime(tabela, m);
        libera(tabela, m);
    }
    return 0;
}
