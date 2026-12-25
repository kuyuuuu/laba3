#ifndef FILE_H
#define FILE_H

#include "queue.h"

int count_lines (char *filename); // -1 - ошибка, все остальное количество строк
int save_queue_to_file(char *filename, Queue *queue, char *label, int should_append); // 1 - успешно, 0 - ошибка
int load_two_queues(char *filename, Queue *original, Queue *sorted); // 1 - успешно, 0 - ошибка
int load_one_queue(char *filename, Queue *queue, int has_label); // 1 - успешно, 0 - ошибка

#endif