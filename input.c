#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <limits.h>
#include "input.h"

#define READ_CHUNK_SIZE 512


char *read_dynamic_line(FILE *stream, int *out_error) // 0 - успешно, 1 - ошибка
{
    if (out_error != NULL)
    {
        *out_error = 0;
    }

    if (stream == NULL)
    {   
        if (out_error != NULL)
        {
            *out_error = 1;
        }
        return NULL;
    }

    char chunk[READ_CHUNK_SIZE];
    char *line = NULL;
    size_t current_length = 0;
    size_t capacity = 0;

    while (fgets(chunk, READ_CHUNK_SIZE, stream) != NULL)
    {
        size_t chunk_length = strlen(chunk);
        size_t required_size = current_length + chunk_length + 1;

        if (capacity < required_size)
        {
            size_t new_capacity;

            if (capacity == 0)
            {
                new_capacity = READ_CHUNK_SIZE;
            }
            else
            {
                new_capacity = capacity * 2;
            }

            char *resized_line = realloc(line, new_capacity);

            if (resized_line != NULL)
            {
                line = resized_line;
            }
            else
            {
                if (out_error != NULL)
                {
                    *out_error = 1;
                }
                free(line);
                return NULL;
            }

            capacity = new_capacity;
        }

        strcpy(line + current_length, chunk);
        current_length = current_length + chunk_length;

        if (chunk_length > 0 && chunk[chunk_length - 1] == '\n')
        {
            break;
        }
    }

    if (ferror(stream))
    {
        if (out_error != NULL)
        {
            *out_error = 1;
        }
        free(line);
        return NULL;
    }

    return line;
}


static int is_whitespace(char symbol) // 1 - да, 0 - нет
{
    if (isblank((unsigned char)symbol) || symbol == '\n' || symbol == '\r')
    {
        return 1;
    }
    return 0;
}


static int parse_next_int(char *line, size_t *position, int *out_number) //1 - успешно, 0 - конец строки, -1 - ошибка
{
    if (line == NULL || position == NULL || out_number == NULL)
    {
        return -1;
    }

    size_t index = *position;

    while (is_whitespace(*(line + index)))
    {
        index = index + 1;
    }

    if (*(line + index) == '\0')
    {
        *position = index;
        return 0;
    }

    int is_negative = 0;

    if (*(line + index) == '-')
    {
        is_negative = 1;
        index = index + 1;
    }
    else if (*(line + index) == '+')
    {
        index = index + 1;
    }

    if (!isdigit((unsigned char)*(line + index)))
    {
        return -1;
    }

    int result = 0;

    while (isdigit((unsigned char)*(line + index)))
    {
        int digit = *(line + index) - '0';

        if (is_negative == 1)
        {
            if (result < INT_MIN / 10 || (result == INT_MIN / 10 && digit > -(INT_MIN % 10)))
            {
                return -1;
            }
            else
            {
                result = result * 10 - digit;
            }
        }
        else
        {
            if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > INT_MAX % 10))
            {
                return -1;
            }
            else
            {
                result = result * 10 + digit;
            }
        }

        index = index + 1;
    }

    if (*(line + index) != '\0' && !is_whitespace(*(line + index)))
    {
        return -1;
    }

    *out_number = result;
    *position = index;
    return 1;
}

int *parse_int_array(char *line, size_t *out_size, int *out_error) // 1 - ошибка ввода, 0 - успешно, -1 - ошибка памяти
{
    if (out_error != NULL)
    {
        *out_error = 0;
    }

    if (out_size != NULL)
    {
        *out_size = 0;
    }

    if (line == NULL || out_size == NULL)
    {
        if (out_error != NULL)
        {
            *out_error = -1;
        }
        return NULL;
    }
    
    int *out_line = NULL;
    size_t capacity = 0;
    size_t size = 0;
    size_t position = 0;
    int number = 0;
    int status = parse_next_int(line, &position, &number);

    while (status == 1)
    {
        if (sizeof(int) * (size + 1) > capacity)
        {
            size_t new_capacity;

            if (capacity == 0)
            {
                new_capacity = READ_CHUNK_SIZE;
            }
            else
            {
                new_capacity = capacity * 2;
            }

            int *resized_out_line = realloc(out_line, new_capacity);

            if (resized_out_line != NULL)
            {
                out_line = resized_out_line;
            }
            else
            {
                if (out_error != NULL)
                {
                    *out_error = -1;
                }
                *out_size = 0;
                free(out_line);
                return NULL;
            }

            capacity = new_capacity;
        }

        *(out_line + size) = number;
        size = size + 1;
        status = parse_next_int(line, &position, &number);
    }

    if (status == -1)
    {
        if (out_error != NULL)
        {
            *out_error = 1;
        }
        *out_size = 0;
        free(out_line);
        return NULL;
    }

    *out_size = size;
    return out_line;
}

int get_int_number(char *line, int *out_number) // 1 - успешно, 0 - ошибка
{
    if (out_number != NULL)
    {
        *out_number = 0;
    }

    if (line == NULL || out_number == NULL)
    {
        return 0;
    }

    int number = 0;
    size_t position = 0;
    int status = parse_next_int(line, &position, &number);

    if (status == 1)
    {
        *out_number = number;
    }
    else
    {
        return 0;
    }

    status = parse_next_int(line, &position, &number);
    
    if (status == 0)
    {
        return 1;
    }

    *out_number = 0;
    return 0;
}