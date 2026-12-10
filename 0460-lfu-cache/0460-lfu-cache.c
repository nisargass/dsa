#include <stdlib.h>

typedef struct Node {
    int key, value, freq;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node *head, *tail;
} List;

typedef struct {
    int capacity, size, minFreq;
    Node *keyMap[100001];
    List *freqMap[200001];
} LFUCache;

Node* createNode(int key, int value) {
    Node* n = malloc(sizeof(Node));
    n->key = key;
    n->value = value;
    n->freq = 1;
    n->prev = n->next = NULL;
    return n;
}

List* createList() {
    List* l = malloc(sizeof(List));
    l->head = createNode(-1, -1);
    l->tail = createNode(-1, -1);
    l->head->next = l->tail;
    l->tail->prev = l->head;
    return l;
}

void removeNode(Node* n) {
    n->prev->next = n->next;
    n->next->prev = n->prev;
}

void insertFront(List* l, Node* n) {
    n->next = l->head->next;
    n->prev = l->head;
    l->head->next->prev = n;
    l->head->next = n;
}

void increaseFreq(LFUCache* obj, Node* n) {
    int f = n->freq;
    List* old = obj->freqMap[f];

    removeNode(n);

    if (f == obj->minFreq &&
        old->head->next == old->tail)
        obj->minFreq++;

    n->freq++;

    if (obj->freqMap[n->freq] == NULL)
        obj->freqMap[n->freq] = createList();

    insertFront(obj->freqMap[n->freq], n);
}

LFUCache* lFUCacheCreate(int capacity) {
    LFUCache* obj = calloc(1, sizeof(LFUCache));
    obj->capacity = capacity;
    return obj;
}

int lFUCacheGet(LFUCache* obj, int key) {
    Node* n = obj->keyMap[key];

    if (n == NULL)
        return -1;

    increaseFreq(obj, n);
    return n->value;
}

void lFUCachePut(LFUCache* obj, int key, int value) {
    if (obj->capacity == 0)
        return;

    Node* n = obj->keyMap[key];

    if (n != NULL) {
        n->value = value;
        increaseFreq(obj, n);
        return;
    }

    if (obj->size == obj->capacity) {
        List* l = obj->freqMap[obj->minFreq];
        Node* del = l->tail->prev;

        removeNode(del);
        obj->keyMap[del->key] = NULL;
        free(del);
        obj->size--;
    }

    n = createNode(key, value);
    obj->keyMap[key] = n;

    if (obj->freqMap[1] == NULL)
        obj->freqMap[1] = createList();

    insertFront(obj->freqMap[1], n);

    obj->minFreq = 1;
    obj->size++;
}

void lFUCacheFree(LFUCache* obj) {
    for (int i = 0; i <= 100000; i++) {
        free(obj->keyMap[i]);
    }

    for (int i = 0; i <= 200000; i++) {
        if (obj->freqMap[i] != NULL) {
            free(obj->freqMap[i]->head);
            free(obj->freqMap[i]->tail);
            free(obj->freqMap[i]);
        }
    }

    free(obj);
}