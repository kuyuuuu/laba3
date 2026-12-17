#include <stddef.h> // чтобы код не ругался на null и при этом не пришлось тащить stdlib, у меня память как у рыбы
#include "sort.h"
#include "queue.h"

int sort_by_selection(Queue *queue)
{
    if (queue == NULL)
    {
        return 0;
    }

    if (queue->BegQ == queue->EndQ)
    {
        return 1;
    }

    Elem *sorted_head = NULL;
    Elem *sorted_tail = NULL;
    Elem *unsorted_head = queue->BegQ;

    while (unsorted_head != NULL)
    {
        Elem *min_elem = unsorted_head;
        Elem *min_prev_elem = NULL;

        Elem *curr_elem = unsorted_head->link;
        Elem *prev_elem = unsorted_head;

        while (curr_elem != NULL)
        {
            if (curr_elem->inf < min_elem->inf)
            {
                min_elem = curr_elem;
                min_prev_elem = prev_elem;
            }

            prev_elem = curr_elem;
            curr_elem = curr_elem->link;
        }

        if (min_elem == unsorted_head)
        {
            unsorted_head = unsorted_head->link;
        }
        else
        {
            min_prev_elem->link = min_elem->link;
        }

        min_elem->link = NULL;

        if (sorted_head == NULL)
        {
            sorted_head = min_elem;
        }
        else
        {
            sorted_tail->link = min_elem;
        }

        sorted_tail = min_elem;
    }

    queue->BegQ = sorted_head;
    queue->EndQ = sorted_tail;

    return 1;
}