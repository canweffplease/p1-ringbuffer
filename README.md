# ringbuffer

## struct
 - arr: passed by user to represent ringbuffer value store
 - size: counter for how many values are currently live in ring buffer
 - cap: must be a power of 2 for AND check for looping, specified by user, array size 
 - head: next value to pop
 - tail: next place to push new value

## methods 
 - rb_init: takes in a rb struct pointer that will hold initialized ring buffer, an array, and size for capacity. returns -1 on fail (not power of 2 size), returns 0 on success. Sets ringbuffers array and capacity as user specified arr and size. 
 - rb_checkhealth is just a test function that prints info
 - rb_push, pushes value at rb->tail, fails on full size
 - rb_pop, pops value from rb at rb->head, fails on empty
 - rb_is_full checks if size counter is capacity
 - rb_is_empty checks if size counter is 0