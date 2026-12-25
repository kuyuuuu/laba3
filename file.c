#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "file.h"
#include "queue.h"
#include "input.h"


int count_lines (char *filename) // -1 - ошибка, все остальное количество строк
{
    if (filename == NULL)
    {
        return -1;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        return -1;
    }

    int status = 0;
    int count = 0;
    char *line = read_dynamic_line(file, &status);

    while (status == 0 && line != NULL)
    {
        free(line);
        count = count + 1;
        line = read_dynamic_line(file, &status);
    }

    if (fclose(file) == EOF)
    {
        return -1;
    }

    if (status == 1)
    {
        return -1;
    }

    return count;
}


static int read_queue_line(FILE *file, Queue *queue, int has_label) // 1 - успешно, 0 - ошибка
{
    if (queue == NULL)
    {
        return 0;
    }

    char *line = read_dynamic_line(file, NULL);

    if (line == NULL)
    {
        return 0;
    }

    char *position = line;
    if (has_label)
    {
        position = strchr(line, ':');
        if (position == NULL)
        {
            free(line);
            return 0;
        }
        position = position + 1;
    }

    size_t size = 0;
    int status = 0;
    int *array = parse_int_array(position, &size, &status);
    free(line);

    if (array == NULL)
    {
        if (status == 0)
        {
            return 1;
        }

        return 0;
    }

    for (size_t i = 0; i < size; i++)
    {
        if (!add_to_queue(queue, *(array + i)))
        {
            free(array);
            return 0;
        }
    }

    free(array);

    return 1;
}


int save_queue_to_file(char *filename, Queue *queue, char *label, int should_append) // 1 - успешно, 0 - ошибка
{
    if (queue == NULL || filename == NULL || label == NULL)
    {
        return 0;
    }

    char *mode = "w";
    
    if (should_append != 0)
    {
        mode = "a";
    }

    FILE *file = fopen(filename, mode);

    if (file == NULL)
    {
        return 0;
    }

    fprintf(file, "%s:", label);

    Queue temporary_queue;
    init_queue(&temporary_queue);

    int value = 0;

    while (!is_queue_empty(queue))
    {
        remove_from_queue(queue, &value);

        fprintf(file, " %d", value);

        if (!add_to_queue(&temporary_queue, value))
        {
            clear_queue(&temporary_queue);
            fclose(file);
            return 0; // здесь теряются все элементы до проблемного и сам проблемный элемент 
        }
    }

    while (!is_queue_empty(&temporary_queue))
    {
        remove_from_queue(&temporary_queue, &value); // тут ошибки не может быть из-за условия цикла

        if (!add_to_queue(queue, value))
        {
            clear_queue(&temporary_queue);
            fclose(file);
            return 0; // здесь теряются все элементы после проблемного и сам проблемный элемент 
        }
    }

    fprintf(file, "\n");
    clear_queue(&temporary_queue);

    if (ferror(file))
    {
        fclose(file);
        return 0;
    }

    if (fclose(file) == EOF)
    {
        return 0;
    }

    return 1;
}


int load_two_queues(char *filename, Queue *original, Queue *sorted) // 1 - успешно, 0 - ошибка
{
    if (filename == NULL || original == NULL || sorted == NULL)
    {
        return 0;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        return 0;
    }

    clear_queue(original);
    clear_queue(sorted);

    if (!(read_queue_line(file, original, 1) && read_queue_line(file, sorted, 1)))
    {  
        clear_queue(original);
        clear_queue(sorted);
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}


int load_one_queue(char *filename, Queue *queue, int has_label) // 1 - успешно, 0 - ошибка
{
    if (filename == NULL || queue == NULL)
    {
        return 0;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        return 0;
    }

    clear_queue(queue);

    if (!read_queue_line(file, queue, has_label))
    {  
        clear_queue(queue);
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}
