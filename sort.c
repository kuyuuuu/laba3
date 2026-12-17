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


static int choose_pivot(Queue *queue) // медиана из трех
{
    Elem *fast = queue->BegQ;
    Elem *slow = queue->BegQ;

    while (fast != NULL && fast->link != NULL)
    {
        slow = slow->link;
        fast = fast->link->link;
    }

    int first = queue->BegQ->inf;
    int mid = slow->inf;
    int last = queue->EndQ->inf;

    if (((first <= mid) && (mid <= last)) || ((first >= mid) && (mid >= last)))
    {
        return mid;
    }

    if (((mid <= first) && (first <= last)) || ((mid >= first) && (first >= last)))
    {
        return first;
    }

    return last;
}


static void split_by_pivot(Queue *queue, int pivot, Queue *less, Queue *equal, Queue *greater)
{
    less->BegQ = NULL;
    less->EndQ = NULL;

    equal->BegQ = NULL;
    equal->EndQ = NULL;

    greater->BegQ = NULL;
    greater->EndQ = NULL;

    Elem *curr_elem = queue->BegQ;

    while (curr_elem != NULL)
    {
        Elem *next_elem = curr_elem->link;
        Queue *target;

        if (curr_elem->inf < pivot)
        {
            target = less;
        }
        else if (curr_elem->inf > pivot)
        {
            target = greater;
        }
        else
        {
            target = equal;
        }

        curr_elem->link = NULL;

        if (target->BegQ == NULL)
        {
            target->BegQ = curr_elem;
        }
        else
        {
            target->EndQ->link = curr_elem;
        }

        target->EndQ = curr_elem;
        curr_elem = next_elem;
    }

    queue->BegQ = NULL;
    queue->EndQ = NULL;
}


int sort_by_hoare(Queue *queue)
{
    if (queue == NULL)
    {
        return 0;
    }

    if (queue->BegQ == queue->EndQ)
    {
        return 1;
    }

    int pivot = choose_pivot(queue);
    Queue less;
    Queue equal;
    Queue greater;

    split_by_pivot(queue, pivot, &less, &equal, &greater);
    sort_by_hoare(&less);
    sort_by_hoare(&greater);

    if (less.EndQ != NULL)
    {
        less.EndQ->link = equal.BegQ;
    }
    if (equal.EndQ != NULL)
    {
        equal.EndQ->link = greater.BegQ;
    }

    if (less.BegQ != NULL)
    {
        queue->BegQ = less.BegQ;
    }
    else
    {
        queue->BegQ = equal.BegQ;
    }

    if (greater.BegQ != NULL)
    {
        queue->EndQ = greater.EndQ;
    }
    else
    {
        queue->EndQ = equal.EndQ;
    }

    return 1;
}