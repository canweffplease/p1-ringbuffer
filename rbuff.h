#ifndef RBUFF_H
#define RBUFF_H

#include <stddef.h>

typedef struct{
    int *arr;
    size_t size;
    size_t cap;
    size_t head;
    size_t tail;
} rb;
int rb_init(rb *rbuff, int *arr, size_t size);
void rb_checkhealth(rb *rbuff);
int rb_push(int val, rb *rbuff);
int rb_pop(int *val, rb *rbuff); // returns -1 if error, 0 if success, puts value in *val
int rb_is_full(rb *rbuff);
int rb_is_empty(rb *rbuff);
#endif