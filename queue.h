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

void init_queue(Queue *queue);
int is_queue_empty(Queue *queue);
int add_to_queue(Queue *queue, int value);
int remove_from_queue(Queue *queue, int *out_value);
//?void print_queue(Queue *queue);
void clear_queue(Queue *queue);
//int edit_queue_elem(Queue *queue, int index, int new_value);

#endif