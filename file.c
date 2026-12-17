#include <stdio.h>
#include "file.h"
#include "queue.h"


static int read_queue_line(FILE *file, Queue *queue, int has_label)
{
    int ch;

    if (has_label)
    {
        do
        {
            ch = fgetc(file);
        } while (ch != ':' && ch != '\n' && ch != EOF);

        if (ch != ':')
        {
            return 0;
        }
    }

    ch = fgetc(file);
    while (ch != '\n' && ch != EOF)
    {
        if (ch == ' ' || ch == '\t' || ch == '\r')
        {
            ch = fgetc(file);
            continue;
        }

        ungetc(ch, file);
        int value;

        if (fscanf(file, "%d", &value) != 1)
        {
            return 0;
        }

        if (!add_to_queue(queue, value))
        {
            return 0;
        }

        ch = fgetc(file);
    }

    return 1;
}


int save_queue_to_file(char *filename, Queue *queue, char *label, int should_append)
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
    Elem *current_elem = queue->BegQ;

    while (current_elem != NULL)
    {
        fprintf(file, " %d", current_elem->inf);
        current_elem = current_elem->link;
    }

    fprintf(file, "\n");
    fclose(file);

    return 1;
}


int load_two_queues(char *filename, Queue *original, Queue *sorted)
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


int load_one_queue(char *filename, Queue *queue)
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

    if (!read_queue_line(file, queue, 0))
    {  
        clear_queue(queue);
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}
