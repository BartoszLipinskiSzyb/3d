#include "linked_list.h"
#include <stdint.h>
#include <stdio.h>

Node *Node_new(void *value, size_t val_size){
    Node *node = malloc(sizeof(Node));
    node->val = value;
    node->val_size = val_size;
    return node;
}

void Node_destroy(Node *node) {
    free(node->val);
    free(node);
}

LL *LL_new() {
    LL *ll = malloc(sizeof(LL));
    ll->len = 0;
    return ll;
}

void LL_init(LL *ll, void *value, size_t val_size){
    Node *node = Node_new(value, val_size);

    ll->head = node;
    ll->tail = node;
    ll->len = 1;
}

Node *LL_get(LL *ll, int idx){
    if (idx < 0 || idx >= ll->len) {
        printf("idx: %d\n", idx);
        printf("get: Index out of LL range");
        exit(-1);
    }

    Node *curr = ll->head;
    for (int i = 0; i < idx; ++i) {
        curr = curr->next;
    }
    return curr;
}

void LL_push(LL *ll, void *value, size_t val_size) {
    if (ll->len == 0){
        LL_init(ll, value, val_size);
        return;
    }

    //printf("pushing %c curr len is %d\n", value, ll->len);

    Node *node = Node_new(value, val_size);
    node->prev = ll->tail;
    ll->tail->next = node;
    ll->tail = node;
    ll->len += 1;
}

Node* LL_pop(LL *ll) {
    if (ll->len <= 0) {
        printf("Nothing to pop");
        exit(-1);
    }

    Node* node = ll->tail;
    
    ll->tail = ll->tail->prev;
    ll->tail->next = NULL;

    ll->len -= 1;

    return node;
}

void LL_shift(LL *ll, void *value, size_t val_size){
    if (ll->len == 0){
        LL_init(ll, value, val_size);
        return;
    }

    Node *new = Node_new(value, val_size);
    
    new->next = ll->head;
    ll->head->prev = new;
    ll->head = new;
    ll->len += 1;
}

Node *LL_unshift(LL *ll){
    if (ll->len <= 0) {
        printf("Nothing to unshift");
        exit(-1);
    }

    void *node = ll->head;
    if (ll->len == 1){
        ll->head = NULL;
        ll->len -= 1;
        return node;
    }

    ll->len -= 1;
    ll->head->next->prev = NULL;
    ll->head = ll->head->next;

    return node;
}

void LL_insert(LL *ll, int idx, void *value, size_t val_size) {
    if (ll->len == 0){
        LL_init(ll, value, val_size);
        return;
    }

    if (idx < 0 || idx >= ll->len) {
        printf("insert: Index out of LL range");
        exit(-1);
    }

    Node *prev = LL_get(ll, idx);
    Node *new = Node_new(value, val_size);

    new->next = prev->next;
    new->prev = prev;
    prev->next->prev = new;
    prev->next = new;

    ll->len += 1;
}

Node *LL_removeAt(LL *ll, int idx) {
    if (idx < 0 || idx >= ll->len) {
        printf("remove: Index out of LL range");
        exit(-1);
    }

    Node *to_delete = LL_get(ll, idx);

    if (idx == 0){
        return LL_unshift(ll);
    }

    if (idx < ll->len){
        to_delete->prev->next = to_delete->next;
        to_delete->next->prev = to_delete->prev;
    } else {
        to_delete->prev->next = NULL;
        ll->tail = to_delete->prev;
    }

    ll->len -= 1;

    return to_delete;
}

// TODO: dangerous function
int LL_indexOf(LL *ll, void *value) {
    if (ll->len == 0){
        return -1;
    }

    Node *curr = ll->head;
    for(int i = 0; i < ll->len; ++i){ 
        if (curr->val == value) {
            return i;
        }
        curr = curr->next;
    }

    return -1;
}

int LL_remove(LL *ll, void *value) {
    int idx = LL_indexOf(ll, value);
    if (idx == -1){
        return -1;
    }
    LL_removeAt(ll, idx);
    return 0;
}

void LL_print(LL *ll){
    Node *curr = ll->head;
    for (int i = 0; i < ll->len && curr != NULL; ++i) {
        const uint8_t *bytes = curr->val;
        for (int j = 0; j < curr->val_size; j++) {
            printf("0x%02x ", bytes[j]);
        }
        printf("\n");
        curr = curr->next;
    }
    printf("\n");
}
