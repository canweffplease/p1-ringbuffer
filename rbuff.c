#include <stdio.h>
#include "rbuff.h"
/*
Rules: no malloc, so storage is a fixed array. Make the size a compile-time constant. Pushing onto a full buffer must fail cleanly, not overwrite data silently.
Stretch: require a power-of-two size and replace % with a bitmask. Explain why that’s faster.
Check yourself: how do you tell “full” from “empty” when the read and write positions are equal? (There are at least two common answers.) If an interrupt pushes while your main code pops, which variables could get corrupted, and why?
*/



int rb_init(rb *ringbuff, int *arr, size_t len) {
    //memset(ringbuff, 0, *ringbuff);
    //ringbuff->tail = - 1;
    if ((len == 0) || (len & (len - 1)) != 0) {
        *ringbuff = (rb){ .cap = 0, .arr = NULL};
        return -1;
    }
    *ringbuff = (rb){ .cap = len, .arr = arr};
    return 0;
}

void rb_checkhealth(rb *ringbuff) {
    printf("size: %zu, head: %zu, tail: %zu, cap: %zu\n", ringbuff->size, ringbuff->head, ringbuff->tail, ringbuff->cap);
}

int rb_push(int x, rb *ringbuff) {
    // on capacity reach return -1
    if (ringbuff->size == ringbuff->cap) {
        return -1;
    }
    ringbuff->arr[ringbuff->tail] = x;
    // capacity
    //printf("index: %d\n", index);
    ringbuff->tail += 1;
    ringbuff->tail &= ringbuff->cap - 1;
    /*if (ringbuff->tail == ringbuff->cap) {
        ringbuff->tail = 0;
    }*/
    ringbuff->size += 1;
    return 0;
}

int rb_pop(int *val, rb *ringbuff) { // give the int val as a pointer? 
    if (ringbuff->size == 0) return -1;
    int value = ringbuff->arr[ringbuff->head];
    ringbuff->head += 1;
    if (ringbuff->head == ringbuff->cap) {
        ringbuff->head = 0;
    }
    ringbuff->size -= 1;
    *val = value; // return val
    return 0; // return code
}

int rb_is_full(rb *ringbuff) {
    return ringbuff->size == ringbuff->cap;
}
int rb_is_empty(rb *ringbuff) {
    return ringbuff->size == 0;
}