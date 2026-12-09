#ifndef RINGBUF_H
#define RINGBUF_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

typedef struct ringBufferStruct {
    int length;
    int capacity;
    int head;
    int tail;
    void** arr;
    size_t val_size;
} RingBuffer;

RingBuffer* RingBuffer_new(int capacity, size_t val_size);

void* RingBuffer_get(RingBuffer* rb, int idx);

void RingBuffer_set(RingBuffer* rb, int idx, void* value);

RingBuffer* RingBuffer_checkOverflow(RingBuffer* rb);

RingBuffer* RingBuffer_push(RingBuffer* rb, void* value);

void* RingBuffer_pop(RingBuffer* rb);

RingBuffer* RingBuffer_enqueue(RingBuffer* rb, void* value);

void* RingBuffer_deque(RingBuffer* rb);

void RingBuffer_print(RingBuffer* rb);

// void RingBuffer_printRaw(RingBuffer* rb);

RingBuffer* RingBuffer_appendArr(RingBuffer* rb, void** arr, int arr_size);
RingBuffer* RingBuffer_appendArrCopy(RingBuffer* rb, void* arr, int arr_size);

#endif
