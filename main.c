#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include "queue.h"
#include "input.h"
#include "file.h"
#include "queue_utils.h"
#include "sort.h"

#define FILE_NAME "last_run.txt"


static int ask_one_option(int *out_value) // 1 - успешно, 0 - EOF, -1 - ошибка
{
    int status = 0;
    int number = 0;

    while (status == 0)
    {
        char *line = read_dynamic_line(stdin, &status);

        if (status == 1)
        {
            printf("An error has occurred.\n\n");
            free(line);
            return -1;
        }

        if (line == NULL)
        {
            printf("You decided to quit.\n\n");
            return 0;
        }

        status = get_int_number(line, &number);
        if (status == 0)
        {
            printf("Error! Please enter an integer which is not less than %d and not greater than %d.\n\n", INT_MIN, INT_MAX);
        }

        free(line);
    } 

    *out_value = number;
    return 1;
}


static int ask_two_options(int first, int second, int *out_value) // 1 - успешно, 0 - EOF, -1 - ошибка
{
    int status = 0;
    int number = 0;

    while (status == 0)
    {
        char *line = read_dynamic_line(stdin, &status);

        if (status == 1)
        {
            printf("An error has occurred.\n\n");
            free(line);
            return -1;
        }

        if (line == NULL)
        {
            printf("You decided to quit.\n\n");
            return 0;
        }

        status = get_int_number(line, &number);
        if (status == 0 || (number != first && number != second))
        {
            status = 0;
            printf("Error! Please enter an integer - %d or %d.\n\n", first, second);
        }

        free(line);
    } 

    *out_value = number;
    return 1;
}


static int get_queue_from_array(int *array, size_t size, Queue *queue) // 1 - успешно, 0 - ошибка
{
    int status = 0;

    for (size_t index = 0; index < size; index++)
    {
        status = add_to_queue(queue, *(array + index));

        if (status == 0)
        {
            return 0;
        }
    }

    return 1;
}


static int ask_queue(Queue *queue) // 1 - успешно, 0 - EOF, -1 - ошибка
{
    int status = 1;
    int *array = NULL;
    size_t size = 0;

    while (status == 1)
    {
        char *line = read_dynamic_line(stdin, &status);

        if (status == 1)
        {
            printf("An error has occurred.\n\n");
            free(line);
            return -1;
        }

        if (line == NULL)
        {
            printf("You decided to quit.\n\n");
            return 0;
        }

        array = parse_int_array(line, &size, &status);

        if (status == -1)
        {
            printf("An error has occurred.\n\n");
            free(line);
            free(array);
            return -1;
        }

        if (status == 1)
        {
            printf("\nEnter a series of whole numbers, not fractions or other symbols. They must be no less than %d and no greater than %d.\n\n", INT_MIN, INT_MAX);
        }
        else if (size == 0)
        {
            printf("Enter a non-empty sequence of numbers.\n\n");
            status = 1;
        }

        free(line);
    }

    status = get_queue_from_array(array, size, queue);

    if (status == 0)
    {
        printf("An error has occurred.\n\n");
        free(array);
        return -1; 
    }

    free(array);
    return 1;
}


static int ask_edit_queue(Queue *queue) // 1 - успешно, 0 - EOF, -1 - ошибка
{
    int number = 1;
    int status = 0;

    while (number == 1)
    {
        printf("\nDo you want to change any element?\n"
            "1 - yes.\n"
            "2 - no.\n");

        status = ask_two_options(1, 2, &number);

        if (status <= 0)
        {
            return status;
        }

        if (number == 1)
        {
            status = 0;

            while (status == 0)
            {
                printf("\nEnter the index of the element to be modified. The count starts from 1.\n");

                int index = -1;
                status = ask_one_option(&index);

                if (status <= 0)
                {
                    return status;
                }

                printf("\nEnter a new value for the item being modified.\n");

                int value = 0;
                status = ask_one_option(&value);

                if (status <= 0)
                {
                    return status;
                }

                status = edit_queue_elem(queue, index, value);

                if (status == -1)
                {
                    printf("An error has occurred.\n\n");
                    return -1;
                }
                else if (status == 0)
                {
                    printf("Enter a valid index.\n\n");
                }

                // ПРОВЕРКИ НА 1 СПЕЦИАЛЬНО НЕТ ПОТОМУ ЧТО ВЫШЕ УЖЕ ОТРЕЗАЕТСЯ ПУСТАЯ ОЧЕРЕДЬ (не дает ее ввести) 
            }

            printf("New queue: ");
            status = print_queue(queue);

            if (status == 0)
            {
                printf("An error has occurred.\n\n");
                return -1;
            }
        }
    }

    return 1;
}


static int ask_and_sort(Queue *queue) // 1 - успешно, 0 - EOF, -1 - ошибка
{
    printf("\nSelect sorting:\n"
        "1 - direct selection sorting.\n"
        "2 - quicksort (Hoare).\n");

    int number = 0;
    int status = ask_two_options(1, 2, &number);

    if (status <= 0)
    {
        return status;
    }

    if (number == 1)
    {
        status = sort_by_selection(queue);
    }
    else
    {
        status = sort_by_hoare(queue);
    }

    if (status == 0)
    {
        printf("An error has occurred.\n\n");
        return -1;
    }

    return 1;
}




int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        int keep_working = 0;

        do
        {
            printf("\nIf you want to enter a series of numbers, enter 1.\n"
                "If you want to exit the program, enter 0.\n");
            
            int status = 0;
            int number = 0;
            
            status = ask_two_options(0, 1, &number);

            if (status <= 0)
            {
                return (status < 0);
            }

            if (number == 0)
            {
                printf("You decided to quit.\n\n");
                return 0;
            }


            printf("\nPlease enter a series of whole numbers separated by spaces.\n");

            Queue queue;
            init_queue(&queue);

            status = ask_queue(&queue);

            if (status <= 0)
            {
                clear_queue(&queue);
                return (status < 0);
            }


            status = ask_edit_queue(&queue);

            if (status <= 0)
            {
                clear_queue(&queue);
                return (status < 0);
            }


            status = save_queue_to_file(FILE_NAME, &queue, "Original", 0);

            if (status == 0)
            {
                clear_queue(&queue);
                printf("An error has occurred.\n\n");
                return 1;
            }

            
            status = ask_and_sort(&queue);

            if (status <= 0)
            {
                clear_queue(&queue);
                return (status < 0);
            }


            status = save_queue_to_file(FILE_NAME, &queue, "Sorted", 1);

            if (status == 0)
            {
                clear_queue(&queue);
                printf("An error has occurred.\n\n");
                return 1;
            }


            printf("\nSorted queue: ");
            status = print_queue(&queue);
            clear_queue(&queue);

            if (status == 0)
            {
                printf("An error has occurred.\n\n");
                return 1;
            }


            printf("If you want to restart the program, enter 1.\n"
                "If you want to exit the program, enter 0.\n");

            status = ask_two_options(0, 1, &keep_working);

            if (status <= 0)
            {
                return (status < 0);
            }

        } while (keep_working);

        printf("You decided to quit.\n\n");

        return 0;
    }

    if (argc == 3)
    {
        if (strcmp(argv[1], "--file") == 0 && argv[2][0] != '\0')
        {   
            int count = count_lines(argv[2]);

            if (count == -1)
            {
                printf("An error has occurred.\n\n");
                return 1;
            } 

            if (count == 0)
            {
                printf("The file is empty.\n\n");
            }

            if (count == 1)
            {
                int status = 0;

                Queue queue;
                init_queue(&queue);

                status = load_one_queue(argv[2], &queue, 1);

                if (status == 0)
                {
                    printf("An error has occurred.\n\n");
                    return 1;
                }

                printf("\nOriginal: ");
                status = print_queue(&queue);
                clear_queue(&queue);

                if (status == 0)
                {
                    printf("An error has occurred.\n\n");
                    return 1;
                }
            }

            if (count == 2)
            {
                int status = 0;

                Queue original_queue;
                init_queue(&original_queue);

                Queue sorted_queue;
                init_queue(&sorted_queue);

                status = load_two_queues(argv[2], &original_queue, &sorted_queue);

                if (status == 0) // обе очереди сами внутри чистятся
                {
                    printf("An error has occurred.\n\n"); 
                    return 1;
                }

                printf("\nOriginal: ");
                status = print_queue(&original_queue);
                clear_queue(&original_queue);

                if (status == 0)
                {
                    clear_queue(&sorted_queue);
                    printf("An error has occurred.\n\n");
                    return 1;
                }

                printf("Sorted: ");
                status = print_queue(&sorted_queue);
                clear_queue(&sorted_queue);

                if (status == 0)
                {
                    printf("An error has occurred.\n\n");
                    return 1;
                }
            }

            if (count > 2)
            {
                printf("Incorrect file!\n\n");
                return 1;
            }

            return 0;
        }
    }


    printf("Error!\n"
        "Please run the program in one of the following formats:\n"
        "./laba3.exe --file <filename>\n"
        "./laba3.exe\n\n");
    return 1;
}