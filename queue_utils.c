#include <stdio.h>
#include "queue_utils.h"
#include "queue.h"


int print_queue(Queue *queue) // 1 - успешно, 0 - ошибка
{
    if (is_queue_empty(queue))
    {
        printf("Queue is empty right now.\n\n");
        return 1;
    }

    Queue temporary_queue;
    init_queue(&temporary_queue);
    int value = 0;

    printf("Queue:");

    while (!is_queue_empty(queue))
    {
        remove_from_queue(queue, &value); // тут ошибки не может быть из-за условия цикла

        printf(" %d", value);

        if (!add_to_queue(&temporary_queue, value))
        {
            clear_queue(&temporary_queue);
            printf("\n\n");
            return 0; // здесь теряются все элементы до проблемного и сам проблемный элемент 
        }
    }

    while (!is_queue_empty(&temporary_queue))
    {
        remove_from_queue(&temporary_queue, &value); // тут ошибки не может быть из-за условия цикла

        if (!add_to_queue(queue, value))
        {
            clear_queue(&temporary_queue);
            printf("\n\n");
            return 0; // здесь теряются все элементы после проблемного и сам проблемный элемент 
        }
    }

    clear_queue(&temporary_queue);
    printf("\n\n");
    return 1;
}

int edit_queue_elem(Queue *queue, int index, int new_value) // 2 - успешно, 1 - пустая очередь, 0 - неправильный индекс, -1 - ошибка
{
    if (is_queue_empty(queue))
    {
        return 1;
    }

    if (index < 1)
    {
        return 0;
    }

    Queue temporary_queue;
    init_queue(&temporary_queue);
    int value = 0;
    int position = 0;

    while (!is_queue_empty(queue))
    {
        position = position + 1;

        remove_from_queue(queue, &value); // тут ошибки не может быть из-за условия цикла

        if (position == index)
        {
            value = new_value;
        }

        if (!add_to_queue(&temporary_queue, value))
        {
            clear_queue(&temporary_queue);
            return -1; // здесь теряются все элементы до проблемного и сам проблемный элемент 
        }
    }

    while (!is_queue_empty(&temporary_queue))
    {
        remove_from_queue(&temporary_queue, &value); // тут ошибки не может быть из-за условия цикла

        if (!add_to_queue(queue, value))
        {
            clear_queue(&temporary_queue);
            return -1; // здесь теряются все элементы после проблемного и сам проблемный элемент 
        }
    }

    clear_queue(&temporary_queue);

    if (position < index)
    {
        return 0;
    }

    return 2;
}