#ifndef RLIST_H
#define RLIST_H

#include <stddef.h>

typedef struct rbnode {
    struct rbnode *next;
    int val;
} rbnode;

typedef struct {
    rbnode *head;
    rbnode *tail;
    size_t size;
    size_t cap;
} rblist;


void rblist_init(rblist *rbl, rbnode *rbarr, size_t size);
void rblist_checkhealth(rblist *rbl);
int rblist_push(rblist *rbl, int val);
int rblist_pop(rblist *rbl, int *val); // returns -1 if error, 0 if success, puts value in *val
int rblist_is_full(rblist *rbl);
int rblist_is_empty(rblist *rbl);
size_t rblist_size(rblist *rbl);

#endif