#include "ringbuf.h"
#include <stdint.h>
#include <stdio.h>

RingBuffer* RingBuffer_new(int capacity, size_t val_size){
    RingBuffer *rb = malloc(sizeof(RingBuffer));

    rb->capacity = capacity;
    rb->val_size = val_size;
    rb->arr = malloc(val_size * capacity);
    rb->head = 0;
    rb->tail = 0;
    rb->length = 0;

    return rb;
}

void* RingBuffer_get(RingBuffer* rb, int idx) {
    return rb->arr[(rb->head + idx) % rb->capacity];
}

void RingBuffer_set(RingBuffer* rb, int idx, void* value) {
    rb->arr[(rb->head + idx) % rb->capacity] = value;
}

RingBuffer* RingBuffer_checkOverflow(RingBuffer* rb){
    if(rb->length == rb->capacity){
        /* printf("Przepelniono RingBuffer\n"); */
        //exit(-1);

        // tworzenie nowego 2x wiêkszego buforu w przypadku przepe³nienia
        RingBuffer* rb_new = RingBuffer_new(rb->capacity * 2, rb->val_size);
        rb_new->tail = rb->length;
        rb_new->length = rb->length;

        // przepisywanie do nowego buforu
        for(int i = 0; i < rb->length; ++i){
            RingBuffer_set(rb_new, i, RingBuffer_get(rb, i));
        }

        rb = rb_new;
    }

    return rb;
}

RingBuffer* RingBuffer_push(RingBuffer* rb, void* value){
    rb = RingBuffer_checkOverflow(rb);

    RingBuffer_set(rb, rb->tail, value);
    ++rb->tail;
    rb->tail %= rb->capacity;
    ++rb->length;
    return rb;
}

void* RingBuffer_pop(RingBuffer* rb){
    if(rb->length == 0){
        return NULL;
    }
    --rb->tail;
    if(rb->tail < 0){
        rb->tail += rb->capacity;
    }
    --rb->length;
    return RingBuffer_get(rb, rb->length);
}

RingBuffer* RingBuffer_enqueue(RingBuffer* rb, void* value){
    rb = RingBuffer_checkOverflow(rb);

    --rb->head;
    if(rb->head < 0){
        rb->head += rb->capacity;
    }
    ++rb->length;

    RingBuffer_set(rb, 0, value);

    return rb;
}

void* RingBuffer_deque(RingBuffer* rb){
    if(rb->length == 0){
        return NULL;
    }

    void* value = RingBuffer_get(rb, 0);
    //RingBuffer_set(rb, 0, 0x00);
    ++rb->head;
    --rb->length;

    return value;
}

void RingBuffer_print(RingBuffer* rb){
    printf("(");
    for(int i = 0; i < rb->length; ++i){
        const uint8_t *bytes = (uint8_t*)RingBuffer_get(rb, i);
        printf("%d: 0x", i);
        for (int j = 0; j < rb->val_size; ++j) {
            printf("%02x", bytes[j]);
        }
        if(i != rb->length - 1){
            printf("\n");
        }
    }
    printf(")");
    printf("\nhead: %d", rb->head % rb->capacity);
    printf("\ntail: %d", rb->tail % rb->capacity);
    printf("\nlength: %d", rb->length);
    printf("\ncapacity: %d\n\n\n", rb->capacity);
}

/* void RingBuffer_printRaw(RingBuffer* rb){ */
/*     printf("("); */
/*     for(int i = 0; i < rb->capacity; ++i){ */
/*         printf("0x%x", rb->arr[i] & 0xff); */
/*         if(i != rb->capacity - 1){ */
/*             printf(", "); */
/*         } */
/*     } */
/*     printf(")"); */
/*     printf("\nhead: %d", rb->head % rb->capacity); */
/*     printf("\ntail: %d", rb->tail % rb->capacity); */
/*     printf("\nlength: %d", rb->length); */
/*     printf("\ncapacity: %d\n\n\n", rb->capacity); */
/* } */

RingBuffer* RingBuffer_appendArr(RingBuffer *rb, void **arr, int arr_size) {
    for (int i = 0; i < arr_size; ++i) {
        rb = RingBuffer_push(rb, arr[i]);
    }
    return rb;
}

RingBuffer* RingBuffer_appendArrCopy(RingBuffer *rb, void* arr, int arr_size) {
    for (int i = 0; i < arr_size; i += rb->val_size) {
        rb = RingBuffer_push(rb, &arr[i]);
    }
    return rb;
}
