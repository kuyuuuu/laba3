#ifndef QUEUE_H
#define QUEUE_H

typedef struct Elem {
    int inf;
    struct Elem *link;
} Elem;

typedef struct Queue {
    Elem *beg;
    Elem *end;
} Queue;

void init_queue(Queue *queue);
int is_queue_empty(Queue *queue); // 1 - успешно, 0 - ошибка
int add_to_queue(Queue *queue, int value); // 1 - успешно, 0 - ошибка
int remove_from_queue(Queue *queue, int *out_value); // 1 - успешно, 0 - ошибка
void clear_queue(Queue *queue);

#endif