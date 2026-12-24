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


    Answers: 
    1. how do you tell full from empty: i just have a size var and a cap var for comparison. size counts how many elements are in ringbuffer so it can just be checked to see if full or not. another way is a flag once tail is next to head. The flag would trigger on a check of this on push. on pop if this flag is turned on, then it will turn it off.
    2. both push and pop modify size and values stored in the arr. if rb is full, size in pop is modified after value is grabbed, so push interrupt will return -1 because at cap. on empty array, pop will return and not modify anything, so nothing gets corrupted on push interrupt, unless push interrupts before pop size check, then pop will read a value it is not supposed to. the main issue is with size. subtraction is a 3 step process; load size into mem reg, subtract 1, store. If the push interrupt grabs size before the store step, the subraction store step will override the push's modification of size. 
    Stretch. AND is a one cycle step while division is multiple. 
    */



int main(void) {
    rb rbuff;
    int test1[5];
    int test2[0];
    assert(rb_init(&rbuff, test1, 5) == -1);
    assert(rb_init(&rbuff, test2, 0) == -1);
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