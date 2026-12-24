#ifndef QUEUE_UTILS_H
#define QUEUE_UTILS_H

#include "queue.h"

int print_queue(Queue *queue); // 1 - успешно, 0 - ошибка
int edit_queue_elem(Queue *queue, int index, int new_value); // 2 - успешно, 1 - пустая очередь, 0 - неправильный индекс, -1 - ошибка

#endif