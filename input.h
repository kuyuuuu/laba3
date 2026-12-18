#ifndef INPUT_H
#define INPUT_H

typedef struct IntResult {
    int value;
    int eof;
} IntResult;

struct IntResult get_int_number(char *prompt, int min_value, int max_value);

#endif