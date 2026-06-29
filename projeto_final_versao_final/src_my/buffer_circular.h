#ifndef BUFFER_CIRCULAR_H
#define BUFFER_CIRCULAR_H
#define BUFFER_SIZE 512
#include <stdbool.h>

typedef struct {
    int data[BUFFER_SIZE];
    int head;  // Índice onde vamos escrever (inserir)
    int tail;  // Índice de onde vamos ler (remover)
    int count; // Quantidade atual de itens no buffer
} CircularBuffer;

// Inicializa o buffer zerando os controles
void initBuffer(CircularBuffer *cb);

// Verifica se está vazio
bool isEmpty(CircularBuffer *cb);

// Verifica se está cheio
bool isFull(CircularBuffer *cb);

// Insere um item no buffer
bool enqueue(CircularBuffer *cb, int value);

// Lê e remove um item do buffer
bool dequeue(CircularBuffer *cb, int *value);

#endif