#include <stddef.h> // чтобы код не ругался на null и size_t и при этом не пришлось тащить stdlib
#include "sort.h"
#include "queue.h"


int sort_by_selection(Queue *queue) // 1 - успешно, 0 - ошибка
{
    if (queue == NULL)
    {
        return 0;
    }

    Queue sorted_queue;
    Queue unsorted_queue;

    init_queue(&sorted_queue);
    init_queue(&unsorted_queue);

    int value = 0;

    while (!is_queue_empty(queue))
    {
        int min = 0;

        remove_from_queue(queue, &min);
        if (!add_to_queue(&unsorted_queue, min))
        {
            clear_queue(&unsorted_queue);
            clear_queue(&sorted_queue);
            return 0; // здесь теряется примерно все))
        }

        while (!is_queue_empty(queue))
        {
            remove_from_queue(queue, &value);

            if (min > value)
            {
                min = value;
            }

            if (!add_to_queue(&unsorted_queue, value))
            {
                clear_queue(&unsorted_queue);
                clear_queue(&sorted_queue);
                return 0; // здесь теряется примерно все))
            }
        }

        while (!is_queue_empty(&unsorted_queue))
        {
            remove_from_queue(&unsorted_queue, &value);

            if (value == min)
            {
                if (!add_to_queue(&sorted_queue, value))
                {
                    clear_queue(&unsorted_queue);
                    clear_queue(&sorted_queue);
                    return 0; // здесь теряется примерно все))
                }
            }
            else
            {
                if (!add_to_queue(queue, value))
                {
                    clear_queue(&unsorted_queue);
                    clear_queue(&sorted_queue);
                    return 0; // здесь теряется примерно все))
                }
            }
        }
    }

    while (!is_queue_empty(&sorted_queue))
    {
        remove_from_queue(&sorted_queue, &value);

        if (!add_to_queue(queue, value))
        {
            clear_queue(&unsorted_queue);
            clear_queue(&sorted_queue);
            return 0; // здесь теряется примерно все))
        }
    }

    return 1;
}


static int get_queue_size(Queue *queue, size_t *out_size) // 1 - успешно, 0 - ошибка
{
    if (out_size == NULL)
    {
        return 0;
    }

    size_t size = 0;

    Queue temporary_queue;
    init_queue(&temporary_queue);

    int value = 0;

    while (!is_queue_empty(queue))
    {
        size = size + 1;

        remove_from_queue(queue, &value); // тут ошибки не может быть из-за условия цикла

        if (!add_to_queue(&temporary_queue, value))
        {
            clear_queue(&temporary_queue);
            return 0; // здесь теряются все элементы до проблемного и сам проблемный элемент 
        }
    }

    while (!is_queue_empty(&temporary_queue))
    {
        remove_from_queue(&temporary_queue, &value); // тут ошибки не может быть из-за условия цикла

        if (!add_to_queue(queue, value))
        {
            clear_queue(&temporary_queue);
            return 0; // здесь теряются все элементы после проблемного и сам проблемный элемент 
        }
    }

    *out_size = size;
    clear_queue(&temporary_queue);
    return 1;
}


static int choose_pivot(Queue *queue, size_t size, int *out_pivot) // 1 - успешно, 0 - ошибка
{
    if (out_pivot == NULL || (is_queue_empty(queue) || size == 0))
    {
        return 0;
    }

    int value = 0;
    int first = 0;
    int middle = 0;
    int last = 0;

    for (size_t index = 0; index < size; index++)
    {
        remove_from_queue(queue, &value); // тут ошибки не может быть из-за проверки в начале файла

        if (index == 0)
        {
            first = value;
        }

        if (index == size - 1)
        {
            last = value;
        }

        if (index == size / 2)
        {
            middle = value;
        }

        if (!add_to_queue(queue, value))
        {
            return 0; // здесь теряется сам проблемный элемент и порядок (сначала после него идет, потом до)
        }
    }

    if (((first <= middle) && (middle <= last)) || ((first >= middle) && (middle >= last)))
    {
        *out_pivot = middle;
        return 1;
    }

    if (((middle <= first) && (first <= last)) || ((middle >= first) && (first >= last)))
    {
        *out_pivot = first;
        return 1;
    }

    *out_pivot = last;
    return 1;
}


static int split_by_pivot(Queue *queue, int pivot, Queue *less, Queue *equal, Queue *greater) // 1 - успешно, 0 - ошибка
{
    init_queue(less);
    init_queue(equal);
    init_queue(greater);

    int value = 0;
    Queue *target;

    while (!is_queue_empty(queue))
    {
        remove_from_queue(queue, &value);
        

        if (value == pivot)
        {
            target = equal;
        }
        else if (value < pivot)
        {
            target = less;
        }
        else
        {
            target = greater;
        }

        if (!add_to_queue(target, value))
        {
            clear_queue(less);
            clear_queue(equal);
            clear_queue(greater);
            return 0;
        }
    }

    return 1;
}


int sort_by_hoare(Queue *queue) // 1 - успешно, 0 - ошибка
{
    if (queue == NULL)
    {
        return 0;
    }

    int status = 0;

    size_t size = 0;
    status = get_queue_size(queue, &size);

    if (status == 0)
    {
        return 0;
    }

    if (size <= 1)
    {
        return 1;
    }

    int pivot = 0;
    status = choose_pivot(queue, size, &pivot);

    if (status == 0)
    {
        return 0;
    }

    Queue less;
    Queue equal;
    Queue greater;

    status = split_by_pivot(queue, pivot, &less, &equal, &greater);

    if (status == 0)
    {
        return 0; // очистка уже внутри сплита
    }

    status = sort_by_hoare(&less);

    if (status == 0)
    {
        clear_queue(&less);
        clear_queue(&equal);
        clear_queue(&greater);
        return 0;
    }

    status = sort_by_hoare(&greater);

    if (status == 0)
    {
        clear_queue(&less);
        clear_queue(&equal);
        clear_queue(&greater);
        return 0;
    }

    int value = 0;

    while (!is_queue_empty(&less))
    {
        remove_from_queue(&less, &value);

        if (!add_to_queue(queue, value))
        {
            clear_queue(&less);
            clear_queue(&equal);
            clear_queue(&greater);
            return 0;
        }
    }

    while (!is_queue_empty(&equal))
    {
        remove_from_queue(&equal, &value);

        if (!add_to_queue(queue, value))
        {
            clear_queue(&less);
            clear_queue(&equal);
            clear_queue(&greater);
            return 0;
        }
    }

    while (!is_queue_empty(&greater))
    {
        remove_from_queue(&greater, &value);

        if (!add_to_queue(queue, value))
        {
            clear_queue(&less);
            clear_queue(&equal);
            clear_queue(&greater);
            return 0;
        }
    }

    clear_queue(&less);
    clear_queue(&equal);
    clear_queue(&greater);

    return 1;
}