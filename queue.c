#include <stdlib.h>
#include <stdio.h>
#include "queue.h"


void init_queue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }
    queue->BegQ = NULL;
    queue->EndQ = NULL;
}


int is_queue_empty(Queue *queue)
{
    if (queue == NULL)
    {
        return 1;
    }

    if (queue->BegQ == NULL)
    {
        return 1;
    }

    return 0;
}


int add_to_queue(Queue *queue, int value)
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

    if (queue->BegQ == NULL)
    {
        queue->BegQ = new_elem;
        queue->EndQ = new_elem;
    }
    else
    {
        queue->EndQ->link = new_elem;
        queue->EndQ = new_elem;
    }

    return 1;
}


int remove_from_queue(Queue *queue, int *out_value)
{
    if (is_queue_empty(queue))
    {
        return 0;
    }

    Elem *removed_elem = queue->BegQ;

    if (out_value != NULL)
    {
        *out_value = removed_elem->inf;
    }

    if (queue->BegQ == queue->EndQ)
    {
        queue->BegQ = NULL;
        queue->EndQ = NULL;
    }
    else
    {
        queue->BegQ = removed_elem->link;
    }

    free(removed_elem);

    return 1;
}


void print_queue(Queue *queue)
{
    if (is_queue_empty(queue))
    {
        printf("Queue is empty right now.\n\n");
        return;
    }

    Elem *current_elem = queue->BegQ;

    printf("Queue:");

    while (current_elem != NULL)
    {
        printf(" %d", current_elem->inf);
        current_elem = current_elem->link;
    }

    printf("\n\n");
}


void clear_queue(Queue *queue)
{
    if (queue == NULL)
    {
        return;
    }

    Elem *current_elem = queue->BegQ;

    while (current_elem != NULL)
    {
        Elem *next_elem = current_elem->link;
        free(current_elem);
        current_elem = next_elem;
    }

    queue->BegQ = NULL;
    queue->EndQ = NULL;
}


int edit_queue_elem(Queue *queue, int index, int new_value)
{
    if (is_queue_empty(queue) || index < 1)
    {
        return 0;
    }

    Elem *current_elem = queue->BegQ;
    int current_index = 1;

    while (current_elem != NULL)
    {
        if (current_index == index)
        {
            current_elem->inf = new_value;
            return 1;
        }

        current_elem = current_elem->link;
        current_index = current_index + 1;
    }

    return 0;
}