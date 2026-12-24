#include <stdio.h>
#include "rlist.h"

void rblist_init(rblist *rbl, rbnode* rbarr, size_t size) {
    rbl->cap = size;
    rbl->size = 0;
    size_t i;

    if (size == 0)
        return;

    rbl->head = &rbarr[0];
    
    rbl->tail = rbl->head;
    for (i = 0; i < rbl->cap - 1; i ++) {
        rbl->head->next = &rbarr[i+1];
        rbl->head = rbl->head->next;
    }
    rbl->head->next = rbl->tail;
    rbl->head = rbl->tail;
    /*printf("rbnode: %zu\n", sizeof(rbnode));
    printf("\tval: %zu\n", offsetof(rbnode, val));
    printf("\tnext: %zu\n", offsetof(rbnode, next));
    printf("rblist: %zu\n", sizeof(rblist));
    printf("\tsize: %zu\n", offsetof(rblist, size));
    printf("\tcap: %zu\n", offsetof(rblist, cap));
    printf("\thead: %zu\n", offsetof(rblist, head));
    printf("\ttail: %zu\n", offsetof(rblist, tail));*/
    

}



void rblist_checkhealth(rblist *rbl) {
    rbnode *index = rbl->tail;
    size_t i;
    for (i = 0; i < rbl->size; i ++) {
        printf("%d ", index->val);
        index = index->next;
    }
    printf("\n");
}

int rblist_push(rblist *rbl, int val) {
    if (rbl->size == rbl->cap)
        return -1;
    rbl->head->val = val;
    rbl->head = rbl->head->next;
    rbl->size += 1;
    return 1;
}

int rblist_pop(rblist *rbl, int *val) {// returns -1 if error, 0 if success, puts value in *val 
    if (rbl->size == 0) {
        return -1;
    }
    *val = rbl->tail->val;
    rbl->tail = rbl->tail->next;
    rbl->size -= 1;
    return 1;
}
int rblist_is_full(rblist *rbl) {
    return rbl->size == rbl->cap;
}
int rblist_is_empty(rblist *rbl) {
    return rbl->size == 0;
}

size_t rblist_size(rblist *rbl) {
    return rbl->size;
}