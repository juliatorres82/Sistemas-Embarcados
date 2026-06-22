#define BUFFER_SIZE 512 
#include <stdbool.h>
#include <stdio.h>
#include "buffer_circular.h"

// Inicializa o buffer zerando os controles
void initBuffer(CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// Verifica se está vazio
bool isEmpty(CircularBuffer *cb) {
    return cb->count == 0;
}

// Verifica se está cheio
bool isFull(CircularBuffer *cb) {
    return cb->count == BUFFER_SIZE;
}

// Insere um item no buffer
bool enqueue(CircularBuffer *cb, int value) {
    if (isFull(cb)) {
        printf("Erro: Buffer cheio.%d\n", value);
        return false; // Falhou ao inserir
    }
    
    cb->data[cb->head] = value;
    cb->head = (cb->head + 1) % BUFFER_SIZE; // O pulo do gato do movimento circular
    cb->count++;
    
    return true; // Sucesso
}

// Lê e remove um item do buffer
bool dequeue(CircularBuffer *cb, int *value) {
    if (isEmpty(cb)) {
        printf("Erro: Buffer vazio!\n");
        return false; // Falhou ao ler
    }
    
    *value = cb->data[cb->tail];
    cb->tail = (cb->tail + 1) % BUFFER_SIZE; // Movimento circular da cauda
    cb->count--;
    
    return true; // Sucesso
}