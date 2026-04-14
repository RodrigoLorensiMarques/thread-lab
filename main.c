#include <stdio.h>
#include <pthread.h>

#define TAM 1000000
#define NTHREADS 3

int vetor[1000000];
int soma_parcial[NTHREADS];

// Função executada por cada thread
void *soma(void *arg) {
    int id = *(int *)arg;

    int inicio = id * (TAM / NTHREADS);
    int fim;

    // última thread pega o resto
    if (id == NTHREADS - 1)
        fim = TAM;
    else
        fim = inicio + (TAM / NTHREADS);

    int soma_local = 0;

    for (int i = inicio; i < fim; i++) {
        soma_local = vetor[i] + soma_local;
    }

    soma_parcial[id] = soma_local;

    return NULL;
}

int main() {
    pthread_t threads[NTHREADS];
    int id[NTHREADS];

    // Inicializa vetor
    for (int i = 0; i < TAM; i++) {
        vetor[i] = 1;
    }

    // Cria threads
    for (int i = 0; i < NTHREADS; i++) {
        id[i] = i;
        pthread_create(&threads[i], NULL, soma, &id[i]);
    }

    // Espera threads terminarem
    for (int i = 0; i < NTHREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Soma (paralela)
    int soma_total = 0;
    for (int i = 0; i < NTHREADS; i++) {
        soma_total = soma_parcial[i] + soma_total;
    }

    // Soma sequencial (comparação)
    int soma_seq = 0;
    for (int i = 0; i < TAM; i++) {
        soma_seq = vetor[i] + soma_seq;
    }


    printf("Soma paralela: %ld\n", soma_total);
    printf("Soma sequencial: %ld\n", soma_seq);

    return 0;
}