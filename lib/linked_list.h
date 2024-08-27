#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct node {
    void *val;
    size_t val_size;
    struct node* next;
    struct node* prev;
} Node;

Node *Node_new(void *value, size_t val_size);

void Node_destroy(Node *node);

typedef struct ll {
    Node *head;
    Node *tail;
    int len;
} LL;

LL *LL_new();

void LL_init(LL *ll, void *value, size_t val_size);

Node *LL_get(LL *ll, int idx);

void LL_push(LL *ll, void *value, size_t val_size);

Node* LL_pop(LL *ll);

void LL_shift(LL *ll, void *value, size_t val_size);

Node* LL_unshift(LL *ll);

void LL_insert(LL *ll, int idx, void *value, size_t val_size);

Node* LL_removeAt(LL *ll, int idx);

int LL_indexOf(LL *ll, void *value);

int LL_remove(LL *ll, void *value);

void LL_print(LL *ll);

#endif
