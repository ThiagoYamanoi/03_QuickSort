/* A estrategia faz sentido, pois colocando a maior particao primeiro na pilha,
   a menor vai ser processada antes. Assim a pilha ocupa O(log n) de memoria.
   Essa estrategia foi implementada no codigo. */
#include<stdio.h>
#include<stdlib.h>
#include"stack.h"

void trocar(int *a, int *b) {
    int aux = *a;
    *a = *b;
    *b = aux;
}

int particionar(int v[], int inicio, int fim) {
    int pivo = v[fim];
    int i = inicio;
    for (int j = inicio; j < fim; j++) {
        if (v[j] <= pivo) {
            trocar(&v[i], &v[j]);
            i++;
        }
    }
    trocar(&v[i], &v[fim]);
    return i;
}

void empilhar(t_stack *pilha, int inicio, int fim) {
    if (inicio < fim) {
        push(pilha, inicio);
        push(pilha, fim);
    }
}

void quickSort(int v[], int n) {
    int max = 2;
    for (int i = n; i > 1; i /= 2) {
        max += 2;
    }
    t_stack *pilha = create_stack(max);
    empilhar(pilha, 0, n - 1);
    while (!is_empty(pilha)) {
        int inicio, fim;
        pop(pilha, &fim);
        pop(pilha, &inicio);
        int pivo = particionar(v, inicio, fim);
        if (pivo - inicio > fim - pivo) {
            empilhar(pilha, inicio, pivo - 1);
            empilhar(pilha, pivo + 1, fim);
        } else {
            empilhar(pilha, pivo + 1, fim);
            empilhar(pilha, inicio, pivo - 1);
        }
    }
    destroy(pilha);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int *v = malloc(sizeof(int) * n);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    quickSort(v, n);
    for (int i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%d", v[i]);
    }
    printf("\n");
    free(v);
    return 0;
}
