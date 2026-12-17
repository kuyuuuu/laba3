#ifndef FILE_H
#define FILE_H

#include "queue.h"

int save_queue_to_file(char *filename, Queue *queue, char *label, int should_append);
int load_two_queues(char *filename, Queue *original, Queue *sorted);
int load_one_queue(char *filename, Queue *queue);

#endif