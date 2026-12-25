#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>

char *read_dynamic_line(FILE *stream, int *out_error); // 0 - успешно, 1 - ошибка
int *parse_int_array(char *line, size_t *out_size, int *out_error); // 1 - ошибка ввода, 0 - успешно, -1 - ошибка памяти
int get_int_number(char *line, int *out_number); // 1 - успешно, 0 - ошибка

#endif