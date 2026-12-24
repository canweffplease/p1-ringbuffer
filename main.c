#include "rbuff.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
/*
Part 1: Relearn C on your PC (no hardware)
1. Ring buffer (about a weekend)
A fixed-size circular queue of bytes with push, pop, is_full and is_empty. This exact structure sits under nearly every serial driver.
Rules: no malloc, so storage is a fixed array. Make the size a compile-time constant. Pushing onto a full buffer must fail cleanly, not overwrite data silently.
Stretch: require a power-of-two size and replace % with a bitmask. Explain why that’s faster.
Check yourself: how do you tell “full” from “empty” when the read and write positions are equal? (There are at least two common answers.) If an interrupt pushes while your main code pops, which variables could get corrupted, and why?
*/



int main(void) {
    rb rbuff;
    int arr[16]; 
    if (rb_init(&rbuff, arr, 16) != 0) {
        printf("fail on size\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < 20; i ++) {
        printf("%d\n", i);
        
        int result = rb_push(i, &rbuff);
        if (result == -1) {
            assert(rbuff.size == rbuff.cap);
        }
    }
    assert(rb_is_full(&rbuff));
    int val = 0;
    for (int i = 0; i < 5; i ++) {
        rb_pop(&val, &rbuff);
        assert(val == i);
        rb_push(i+16, &rbuff);
    }
    int count = 0;
    while (!rb_is_empty(&rbuff)) {
        rb_pop(&val, &rbuff);
        printf("val: %d\n", val);
        assert(val == count + 5);
        count += 1;
    }
    assert(rb_is_empty(&rbuff));
}