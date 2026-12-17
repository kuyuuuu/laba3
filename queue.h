#ifndef QUEUE_H
#define QUEUE_H

typedef struct Elem {
    int inf;
    struct Elem *link;
} Elem;

typedef struct Queue {
    Elem *BegQ;
    Elem *EndQ;
} Queue;

#endif