#include <stdlib.h>
#include "queue.h"


void init_queue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }
    queue->beg = NULL;
    queue->end = NULL;
}


int is_queue_empty(Queue *queue) // 1 - да, 0 - нет
{
    if (queue == NULL)
    {
        return 1;
    }

    if (queue->beg == NULL)
    {
        return 1;
    }

    return 0;
}


int add_to_queue(Queue *queue, int value) // 1 - успешно, 0 - ошибка
{
    if (queue == NULL)
    {
        return 0;
    }

    Elem *new_elem = malloc(sizeof(Elem));

    if (new_elem == NULL)
    {
        return 0;
    }

    new_elem->inf = value;
    new_elem->link = NULL;

    if (queue->beg == NULL)
    {
        queue->beg = new_elem;
        queue->end = new_elem;
    }
    else
    {
        queue->end->link = new_elem;
        queue->end = new_elem;
    }

    return 1;
}


int remove_from_queue(Queue *queue, int *out_value) // 1 - успешно, 0 - ошибка
{
    if (is_queue_empty(queue))
    {
        return 0;
    }

    Elem *removed_elem = queue->beg;

    if (out_value != NULL)
    {
        *out_value = removed_elem->inf;
    }

    if (queue->beg == queue->end)
    {
        queue->beg = NULL;
        queue->end = NULL;
    }
    else
    {
        queue->beg = removed_elem->link;
    }

    free(removed_elem);

    return 1;
}


void clear_queue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }

    Elem *current_elem = queue->beg;

    while (current_elem != NULL)
    {
        Elem *next_elem = current_elem->link;
        free(current_elem);
        current_elem = next_elem;
    }

    queue->beg = NULL;
    queue->end = NULL;
}