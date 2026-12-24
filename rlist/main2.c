#include <stdio.h>
#include "rlist.h"

int main (void) {
    rblist rbl;
    rbnode rbarr[10];
    rblist_init(&rbl, rbarr, 10);
    for (int i = 0; i < 10; i ++) {
        rblist_push(&rbl, i);
    }
    rblist_checkhealth(&rbl);
    printf("%d\n", rblist_is_full(&rbl));
    printf("%d\n", rblist_is_empty(&rbl));
    for (int i = 0; i < 13; i ++) {
        int val;
        if (rblist_pop(&rbl, &val) == 1)
            printf("%d ", val);
    }
    printf("\n");

    return 1;
}